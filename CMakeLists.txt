# CMakeList.txt: CMake-Projektdatei der obersten Ebene. Führen Sie hier die globale Konfiguration aus,
# und schließen Sie Unterprojekte ein.
#
cmake_minimum_required (VERSION 3.24)

# Aktivieren Sie Hot Reload für MSVC-Compiler, sofern unterstützt.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("ShaderDNA")

# Schließen Sie Unterprojekte ein.
add_subdirectory ("ShaderDNA")

option(ENABLE_CLANG_TIDY "Run clang-tidy while building" ON)

if(ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE
        NAMES clang-tidy
        HINTS
            "$ENV{VCINSTALLDIR}/Tools/Llvm/x64/bin"
            "$ENV{VCINSTALLDIR}/Tools/Llvm/bin"
        REQUIRED)

    # /EHsc: tells clang-tidy that exceptions are enabled (fixes the 'throw' error)
       # /EHsc: tells clang-tidy that exceptions are enabled (fixes the 'throw' error)
    # --config-file: use exactly this .clang-tidy, no searching
    set_target_properties(ShaderDNA PROPERTIES
        CXX_CLANG_TIDY "${CLANG_TIDY_EXE};--extra-arg=/EHsc;--config-file=${CMAKE_SOURCE_DIR}/.clang-tidy")
endif()