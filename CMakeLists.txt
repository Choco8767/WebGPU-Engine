cmake_minimum_required(VERSION 3.36)

project(Engine LANGUAGES C CXX)

# Enable Hot Reload for MSVC Compilers
if(POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
        "$<IF:$<OR:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>"
    )
endif()

# C Settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# C++ Settings
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Dependencies
find_package(Dawn CONFIG REQUIRED)
find_package(flecs CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)

# Executable
add_executable(${PROJECT_NAME})

# Subdirectories
add_subdirectory(src)
add_subdirectory(shaders)

# Link Libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    dawn::webgpu_dawn
    flecs::flecs
    glm::glm
    SDL3::SDL3
)

# Add Defines
target_compile_definitions(${PROJECT_NAME} PRIVATE
    GLM_ENABLE_EXPERIMENTAL
)

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION ".")
install(FILES $<TARGET_RUNTIME_DLLS:${PROJECT_NAME}> DESTINATION ".")

# Copy Windows DLLs to Output Directory
if(WIN32)
    find_program(DXCOMPILER_DLL NAMES dxcompiler.dll
        HINTS
            "${_VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/bin"
            "${_VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/debug/bin"
            "$ENV{WindowsSdkDir}/bin/$ENV{WindowsSDKVersion}/x64"
    )

    if(DXCOMPILER_DLL)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${DXCOMPILER_DLL}"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        )
    endif()
endif()
