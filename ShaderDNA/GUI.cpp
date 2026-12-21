#include "GUI.h"

#include "GenomeStorage.h"
#include "Paths.h"

#include <algorithm>
#include <chrono>
#include <format>
#include <random>

GUI::GUI(GLFWwindow* window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    setupTheme();
    loadFont();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");
}

GUI::~GUI()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void GUI::beginFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

bool GUI::Draw(std::array<float, 3>& bg, Evolution& evolution, const ShaderProgram& shader, Framebuffers& framebuffers,
               GLuint VAO)
{
    const bool newGeneration = DrawAttributeWindow(bg, evolution);

    DrawMainViewport(bg, evolution, shader, framebuffers.offspring, VAO);
    DrawSecondViewport(bg, evolution, shader, framebuffers.parents, VAO);

    return newGeneration;
}

void GUI::Render()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

// slider for a value between 0 and 1, displayed as 0 % - 100 %
// the label is placed above because the settings window is narrow
static void PercentSlider(const char* label, float& value)
{
    ImGui::PushID(label);
    ImGui::TextUnformatted(label);
    ImGui::SetNextItemWidth(-FLT_MIN);

    float percent = value * 100.0f;
    if (ImGui::SliderFloat("##value", &percent, 0.0f, 100.0f, "%.0f %%", ImGuiSliderFlags_AlwaysClamp))
        value = percent / 100.0f;

    ImGui::PopID();
}

static void FloatSlider(const char* label, float& value, GeneRange range, const char* format = "%.3f")
{
    ImGui::PushID(label);
    ImGui::TextUnformatted(label);
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::SliderFloat("##value", &value, range.min, range.max, format, ImGuiSliderFlags_AlwaysClamp);
    ImGui::PopID();
}

static void LockBox(const char* label, bool& locked)
{
    const float width = ImGui::GetFrameHeight();

    ImGui::PushID(label);
    ImGui::TextUnformatted(label);
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - width);
    ImGui::Checkbox("##lock", &locked);
    ImGui::PopID();
}

static void LoadGenomeButton(Evolution& evolution)
{
    const bool loadOffspring = ImGui::Button("Load offspring", ImVec2(-FLT_MIN, 0.0f));

    static std::vector<std::filesystem::path> savedGenomes;
    static int selected = -1;       // -1 = nothing selected
    static std::string loadMessage; // survives across frames

    if (!loadMessage.empty())
    {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.35f, 0.35f, 1.0f));
        ImGui::TextWrapped("%s", loadMessage.c_str());
        ImGui::PopStyleColor();
    }

    if (loadOffspring)
    {
        const std::filesystem::path path = Paths::genomesDirectory();
        savedGenomes = GenomeStorage::listGenomeFiles(path);
        selected = -1; 
        ImGui::OpenPopup("Choose Genome"); // signals only "open"
    }

    ImGui::SetNextWindowSize(ImVec2(300.0f, 250.0f), ImGuiCond_Appearing);
    if (ImGui::BeginPopupModal("Choose Genome")) // called every frame
    {
        // scrollable list with fixed height, leaves room for the buttons below
        ImGui::BeginChild("list", ImVec2(0.0f, -ImGui::GetFrameHeightWithSpacing()), ImGuiChildFlags_Borders);
        for (int i = 0; i < static_cast<int>(savedGenomes.size()); ++i)
        {
            if (ImGui::Selectable(savedGenomes[i].filename().string().c_str(), selected == i))
            {
                selected = i;
            }
        }
        ImGui::EndChild();

        ImGui::BeginDisabled(selected < 0); // "Load" only clickable with a selection

        if (ImGui::Button("Load"))
        {
            if (const auto genome = GenomeStorage::load(savedGenomes[selected]))
            {
                evolution.child = *genome;
                evolution.childSelected = true; // make loaded genome as selected for further breeding
                evolution.locked = {}; // unlock all attributes
                loadMessage.clear(); // remove the old error message (if any)
            }
            else
            {
                loadMessage = "Could not load " + savedGenomes[selected].filename().string() +
                              ": the file is invalid or damaged.";
            }
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndDisabled();

        ImGui::SameLine();
        if (ImGui::Button("Cancel"))
        {
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup(); // only inside the if!
    }
}

bool GUI::DrawAttributeWindow(std::array<float, 3>& bg, Evolution& evolution)
{
    const ImGuiViewport* vp = ImGui::GetMainViewport();

    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                                   ImGuiWindowFlags_NoBringToFrontOnFocus;

    // SETTINGS VIEWPORT
    ImGui::SetNextWindowPos(vp->WorkPos);
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x * 0.25f, vp->WorkSize.y));

    ImGui::Begin("Settings", nullptr, flags);

    // EVOLUTION
    ImGui::TextDisabled("EVOLUTION");
    ImGui::Separator();

    ImGui::Text("Generation: %d", evolution.generation);
    ImGui::Text("Seed: %u", evolution.seed);
    const bool newSeed = ImGui::Button("Generate new seed", ImVec2(-FLT_MIN, 0.0f));

    if (newSeed)
    {
        Genome::startEvolution(evolution, std::random_device{}());
    }

    static unsigned int seedInput = 0;
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::InputScalar("##seedInput", ImGuiDataType_U32, &seedInput);
    const bool enteredSeed = ImGui::Button("Apply seed", ImVec2(-FLT_MIN, 0.0f));

    if (enteredSeed)
    {
        Genome::startEvolution(evolution, seedInput);
    }

    ImGui::Separator();

    PercentSlider("Mutation rate", evolution.mutationRate);
    PercentSlider("Mutation strength", evolution.mutationStrength);

    const auto favorites = std::count(evolution.parentSelected.begin(), evolution.parentSelected.end(), true) +
                           (evolution.childSelected ? 1 : 0);
    ImGui::Text("Favorites: %d", static_cast<int>(favorites));

    const bool newGeneration = ImGui::Button("New generation", ImVec2(-FLT_MIN, 0.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("Click patterns to breed only from your favorites.");
    ImGui::PopStyleColor();

    ImGui::Spacing();

    // OFFSPRING
    DrawOffspringAttributes(evolution);

    ImGui::Spacing();

    // PERFORMANCE
    ImGui::TextDisabled("PERFORMANCE");
    ImGui::Separator();

    ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);

    ImGui::End();

    return newGeneration;
}

void GUI::DrawOffspringAttributes(Evolution& evolution)
{
    ImGui::TextDisabled("OFFSPRING");
    ImGui::Separator();

    FloatSlider("Frequency", evolution.child.frequency, frequencyRange);
    LockBox("Lock Frequency", evolution.locked.frequency);
    FloatSlider("Distortion", evolution.child.distortion, distortionRange);
    LockBox("Lock Distortion", evolution.locked.distortion);
    FloatSlider("Speed", evolution.child.speed, speedRange);
    LockBox("Lock Speed", evolution.locked.speed);

    // we need only colorX.r because the other channels
    // are stored in the same struct and will be modified as well
    ImGui::ColorEdit3("ColorA", &evolution.child.colorA.r, ImGuiColorEditFlags_NoInputs);
    ImGui::ColorEdit3("ColorB", &evolution.child.colorB.r, ImGuiColorEditFlags_NoInputs);
    LockBox("Lock ColorA", evolution.locked.colorA);
    LockBox("Lock ColorB", evolution.locked.colorB);

    const bool saveOffspring = ImGui::Button("Save offspring", ImVec2(-FLT_MIN, 0.0f));

    // survive across frames, like seedInput
    static std::string saveMessage;
    static bool saveFailed = false;

    if (saveOffspring)
    {
        const std::filesystem::path path = Paths::newGenomeFilePath();
        bool saved = GenomeStorage::save(evolution.child, path);

        // only set the text here, it is drawn below in every frame
        saveFailed = !saved;
        saveMessage = saved ? "Genome saved in " + path.string() : "Saving genome failed, try again!";
    }

    if (!saveMessage.empty())
    {
        if (saveFailed)
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.35f, 0.35f, 1.0f));

        ImGui::TextWrapped("%s", saveMessage.c_str());

        if (saveFailed)
            ImGui::PopStyleColor();
    }

    LoadGenomeButton(evolution);
    
}

void GUI::DrawShaderImage(const std::array<float, 3>& bg, const DNA& dna, bool& selected, const ShaderProgram& shader,
                          Framebuffer& target, GLuint VAO)
{
    const ImVec2 imageSize = ImGui::GetContentRegionAvail();
    const int width = static_cast<int>(imageSize.x);
    const int height = static_cast<int>(imageSize.y);

    if (width <= 0 || height <= 0)
        return;

    if (target.width != width || target.height != height)
    {
        target.width = width;
        target.height = height;

        glBindTexture(GL_TEXTURE_2D, target.texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    }

    // render in the own framebuffer instead of the default framebuffer
    glBindFramebuffer(GL_FRAMEBUFFER, target.fbo);
    glViewport(0, 0, width, height);
    glClearColor(bg[0], bg[1], bg[2], 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(shader.id);
    glUniform2f(shader.resolution, static_cast<float>(width), static_cast<float>(height));
    glUniform1f(shader.time, static_cast<float>(glfwGetTime()));
    glUniform1f(shader.frequency, dna.frequency);
    glUniform1f(shader.distortion, dna.distortion);
    glUniform1f(shader.speed, dna.speed);
    glUniform3f(shader.colorA, dna.colorA.r, dna.colorA.g, dna.colorA.b);
    glUniform3f(shader.colorB, dna.colorB.r, dna.colorB.g, dna.colorB.b);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

    // back to the default framebuffer
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // display framebuffer texture in ImGui
    ImGui::Image((ImTextureID)(intptr_t)target.texture, imageSize, ImVec2(0, 1), ImVec2(1, 0));

    if (ImGui::IsItemClicked())
        selected = !selected;

    const bool hovered = ImGui::IsItemHovered();
    if (hovered)
        ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);

    if (selected || hovered)
    {
        // white frame on a dark one, so it is visible on every pattern
        const ImVec2 min = ImGui::GetItemRectMin();
        const ImVec2 max = ImGui::GetItemRectMax();
        const float alpha = selected ? 1.0f : 0.4f;
        ImDrawList* drawList = ImGui::GetWindowDrawList();

        drawList->AddRect(ImVec2(min.x + 3, min.y + 3), ImVec2(max.x - 3, max.y - 3),
                          ImGui::GetColorU32(ImVec4(0.0f, 0.0f, 0.0f, alpha)), 0.0f, 0, 6.0f);
        drawList->AddRect(ImVec2(min.x + 2, min.y + 2), ImVec2(max.x - 2, max.y - 2),
                          ImGui::GetColorU32(ImVec4(1.0f, 1.0f, 1.0f, alpha)), 0.0f, 0, 3.0f);
    }
}

void GUI::DrawMainViewport(const std::array<float, 3>& bg, Evolution& evolution, const ShaderProgram& shader,
                           Framebuffer& target, GLuint VAO)
{
    const ImGuiViewport* vp = ImGui::GetMainViewport();

    const float settingsWidth = vp->WorkSize.x * 0.25f;

    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                                   ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + settingsWidth, vp->WorkPos.y));
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x - settingsWidth, vp->WorkSize.y * 0.5f));

    if (ImGui::Begin("Main Viewport", nullptr, flags))
        DrawShaderImage(bg, evolution.child, evolution.childSelected, shader, target, VAO);

    ImGui::End();
}

void GUI::DrawSecondViewport(const std::array<float, 3>& bg, Evolution& evolution, const ShaderProgram& shader,
                             std::array<Framebuffer, POPULATION_SIZE>& targets, GLuint VAO)
{
    const ImGuiViewport* vp = ImGui::GetMainViewport();

    const float settingsWidth = vp->WorkSize.x * 0.25f;
    const float viewportHeight = vp->WorkSize.y * 0.5f;

    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + settingsWidth, vp->WorkPos.y + viewportHeight));
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x - settingsWidth, viewportHeight));

    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                                   ImGuiWindowFlags_NoBringToFrontOnFocus;

    if (!ImGui::Begin("Shader View", nullptr, flags))
    {
        ImGui::End();
        return;
    }

    constexpr int columns = 3;
    constexpr int rows = (POPULATION_SIZE + columns - 1) / columns;

    const ImVec2 available = ImGui::GetContentRegionAvail();
    const ImVec2 spacing = ImGui::GetStyle().ItemSpacing;
    const float childWidth = (available.x - (columns - 1) * spacing.x) / columns;
    const float childHeight = (available.y - (rows - 1) * spacing.y) / rows;

    if (childWidth <= 0.0f || childHeight <= 0.0f)
    {
        ImGui::End();
        return;
    }

    for (int i = 0; i < POPULATION_SIZE; ++i)
    {
        if (i % columns != 0)
            ImGui::SameLine();

        ImGui::PushID(i);

        if (ImGui::BeginChild("Shader", ImVec2(childWidth, childHeight), ImGuiChildFlags_Borders))
            DrawShaderImage(bg, evolution.population[i], evolution.parentSelected[i], shader, targets[i], VAO);

        ImGui::EndChild();
        ImGui::PopID();
    }

    ImGui::End();
}

void GUI::setupTheme()
{
    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();

    // Rounding
    style.WindowRounding = 8.0f;
    style.ChildRounding = 6.0f;
    style.FrameRounding = 5.0f;
    style.PopupRounding = 6.0f;
    style.ScrollbarRounding = 8.0f;
    style.GrabRounding = 5.0f;
    style.TabRounding = 5.0f;

    // Padding
    style.WindowPadding = ImVec2(14, 14);
    style.FramePadding = ImVec2(10, 6);
    style.ItemSpacing = ImVec2(10, 10);
    style.ItemInnerSpacing = ImVec2(8, 6);

    // Borders
    style.WindowBorderSize = 0.0f;
    style.FrameBorderSize = 0.0f;
    style.PopupBorderSize = 1.0f;

    // Scrollbar
    style.ScrollbarSize = 10.0f;
    style.GrabMinSize = 10.0f;

    // Colors
    ImVec4* colors = style.Colors;

    colors[ImGuiCol_WindowBg] = ImVec4(0.075f, 0.080f, 0.105f, 1.0f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.095f, 0.100f, 0.130f, 1.0f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.110f, 0.115f, 0.145f, 1.0f);

    colors[ImGuiCol_Text] = ImVec4(0.92f, 0.93f, 0.96f, 1.0f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.48f, 0.50f, 0.57f, 1.0f);

    colors[ImGuiCol_Border] = ImVec4(0.20f, 0.22f, 0.28f, 1.0f);

    colors[ImGuiCol_FrameBg] = ImVec4(0.14f, 0.15f, 0.19f, 1.0f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.19f, 0.21f, 0.27f, 1.0f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.23f, 0.25f, 0.33f, 1.0f);

    // Buttons
    colors[ImGuiCol_Button] = ImVec4(0.28f, 0.35f, 0.85f, 1.0f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.36f, 0.44f, 0.98f, 1.0f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.22f, 0.29f, 0.72f, 1.0f);

    // Header
    colors[ImGuiCol_Header] = ImVec4(0.18f, 0.21f, 0.31f, 1.0f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.25f, 0.30f, 0.45f, 1.0f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.30f, 0.36f, 0.55f, 1.0f);

    // Titlebar
    colors[ImGuiCol_TitleBg] = ImVec4(0.065f, 0.070f, 0.095f, 1.0f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.095f, 0.105f, 0.145f, 1.0f);

    // Slider
    colors[ImGuiCol_SliderGrab] = ImVec4(0.38f, 0.47f, 0.95f, 1.0f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.48f, 0.56f, 1.0f, 1.0f);

    // Separator
    colors[ImGuiCol_Separator] = ImVec4(0.20f, 0.22f, 0.28f, 1.0f);

    // Tabs
    colors[ImGuiCol_Tab] = ImVec4(0.12f, 0.13f, 0.17f, 1.0f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.25f, 0.30f, 0.55f, 1.0f);
    colors[ImGuiCol_TabSelected] = ImVec4(0.20f, 0.25f, 0.43f, 1.0f);
}

void GUI::loadFont()
{
    const std::filesystem::path fontPath = Paths::executableDirectory() / "assets/fonts/Inter-4.1/InterVariable.ttf";

    // ImGui asserts on missing files in debug builds, so check first
    // and fall back to the built-in font
    std::error_code error;
    if (!std::filesystem::exists(fontPath, error))
    {
        std::cerr << "Font file not found, using default font.\n";
        return;
    }

    ImGuiIO& io = ImGui::GetIO();

    // ImGui expects UTF-8 paths
    const std::u8string utf8Path = fontPath.u8string();

    ImFont* font = io.Fonts->AddFontFromFileTTF(reinterpret_cast<const char*>(utf8Path.c_str()), 17.0f);

    if (font)
    {
        io.FontDefault = font;
    }
    else
    {
        std::cerr << "Could not load font!\n";
    }
}
