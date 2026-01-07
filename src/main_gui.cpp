#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <string>

#include "Patient.h"
#include "Doctor.h"
#include "Resource.h"
#include "FileManager.h"

// -------------------- GUI STATE --------------------
enum class Page {
    Dashboard,
    Emergency,
    Patients,
    Doctors,
    Resources,
    AddPatient
};

static Page currentPage = Page::Dashboard;

// --------------------------------------------------

int main() {
    // -------------------- GLFW INIT --------------------
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    const char* glsl_version = "#version 130";
    GLFWwindow* window = glfwCreateWindow(1200, 700, "Hospital ER System", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // -------------------- IMGUI INIT --------------------
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // -------------------- LOAD DATA --------------------
    std::vector<Patient> patients =
        FileManager::loadPatients("data/patients.csv");

    std::vector<Doctor> doctors =
        FileManager::loadDoctors("data/doctors.csv");

    std::vector<Resource> resources =
        FileManager::loadResources("data/resources.csv");

    // -------------------- MAIN LOOP --------------------
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // ================== MAIN WINDOW ==================
        ImGui::Begin("Hospital ER System",
            nullptr,
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse);

        ImGui::SetWindowSize(ImVec2(1200, 700));
        ImGui::SetWindowPos(ImVec2(0, 0));

        // -------------------- SIDEBAR --------------------
        ImGui::BeginChild("Sidebar", ImVec2(220, 0), true);
        ImGui::Text("🏥 ER SYSTEM");
        ImGui::Separator();

        if (ImGui::Button("Dashboard", ImVec2(200, 40)))
            currentPage = Page::Dashboard;

        if (ImGui::Button("🚨 Emergency Cases", ImVec2(200, 40)))
            currentPage = Page::Emergency;

        if (ImGui::Button("Patients", ImVec2(200, 40)))
            currentPage = Page::Patients;

        if (ImGui::Button("Doctors", ImVec2(200, 40)))
            currentPage = Page::Doctors;

        if (ImGui::Button("Resources", ImVec2(200, 40)))
            currentPage = Page::Resources;

        if (ImGui::Button("➕ Add Patient", ImVec2(200, 40)))
            currentPage = Page::AddPatient;

        ImGui::Separator();
        if (ImGui::Button("Exit", ImVec2(200, 40)))
            glfwSetWindowShouldClose(window, true);

        ImGui::EndChild();

        // -------------------- MAIN AREA --------------------
        ImGui::SameLine();
        ImGui::BeginChild("MainArea", ImVec2(0, 0), true);

        // ================== DASHBOARD ==================
        if (currentPage == Page::Dashboard) {
            ImGui::Text("Hospital Overview");
            ImGui::Separator();

            ImGui::BeginChild("Card1", ImVec2(250, 120), true);
            ImGui::Text("Total Patients");
            ImGui::Text("%d", (int)patients.size());
            ImGui::EndChild();

            ImGui::SameLine();

            int emergencyCount = 0;
            for (auto& p : patients)
                if (p.getPriority() != Priority::Low)
                    emergencyCount++;

            ImGui::BeginChild("Card2", ImVec2(250, 120), true);
            ImGui::Text("Emergency Patients");
            ImGui::Text("%d", emergencyCount);
            ImGui::EndChild();

            ImGui::SameLine();

            ImGui::BeginChild("Card3", ImVec2(250, 120), true);
            ImGui::Text("Doctors Available");
            ImGui::Text("%d", (int)doctors.size());
            ImGui::EndChild();
        }

        // ================== EMERGENCY ==================
        if (currentPage == Page::Emergency) {
            ImGui::Text("🚨 Emergency Patients");
            ImGui::Separator();

            for (auto& p : patients) {
                if (p.getPriority() == Priority::High) {
                    ImGui::TextColored(ImVec4(1, 0, 0, 1),
                        "CRITICAL: %s (%s)",
                        p.getName().c_str(),
                        p.getCondition().c_str());
                }
                else if (p.getPriority() == Priority::Medium) {
                    ImGui::TextColored(ImVec4(1, 0.6f, 0, 1),
                        "URGENT: %s (%s)",
                        p.getName().c_str(),
                        p.getCondition().c_str());
                }
            }
        }

        // ================== PATIENTS ==================
        if (currentPage == Page::Patients) {
            ImGui::Text("All Patients");
            ImGui::Separator();

            for (auto& p : patients) {
                ImGui::BulletText(
                    "%s | Age: %d | %s | %s",
                    p.getName().c_str(),
                    p.getAge(),
                    p.getCondition().c_str(),
                    p.getPriorityStr().c_str()
                );
            }
        }

        // ================== DOCTORS ==================
        if (currentPage == Page::Doctors) {
            ImGui::Text("Doctors");
            ImGui::Separator();

            for (auto& d : doctors) {
                ImGui::BulletText(
    "ID: %s\nName: %s\nSpecialty: %s\nStatus: %s",
    d.getID().c_str(),
    d.getName().c_str(),
    d.getSpecialty().c_str(),
    d.getStatus().c_str()
);

            }
        }

        // ================== RESOURCES ==================
        if (currentPage == Page::Resources) {
            ImGui::Text("Hospital Resources");
            ImGui::Separator();

            for (auto& r : resources) {
                ImGui::BulletText(
                    "%s | %s | %s",
                    r.getName().c_str(),
                    r.getType().c_str(),
                    r.getStatus().c_str()
                );
            }
        }

        // ================== ADD PATIENT ==================
        if (currentPage == Page::AddPatient) {
            static char id[32] = "";
            static char name[64] = "";
            static char condition[64] = "";
            static int age = 0;
            static int priorityIndex = 0;

            const char* priorities[] = { "Low", "Urgent", "Critical" };

            ImGui::Text("Add New Patient");
            ImGui::Separator();

            ImGui::InputText("Patient ID", id, 32);
            ImGui::InputText("Name", name, 64);
            ImGui::InputInt("Age", &age);
            ImGui::InputText("Condition", condition, 64);
            ImGui::Combo("Priority", &priorityIndex, priorities, 3);

            if (ImGui::Button("Add Patient", ImVec2(160, 40))) {
                Priority pr = Priority::Low;
                if (priorityIndex == 1) pr = Priority::Medium;
                if (priorityIndex == 2) pr = Priority::High;

                patients.emplace_back(id, name, age, condition, pr);

                FileManager::savePatients("data/patients.csv", patients);

                id[0] = name[0] = condition[0] = '\0';
                age = 0;
                priorityIndex = 0;
            }
        }

        ImGui::EndChild();
        ImGui::End();

        // -------------------- RENDER --------------------
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    // -------------------- CLEANUP --------------------
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
