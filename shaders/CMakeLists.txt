include("Shaders.cmake")

foreach(SHADER ${SHADERS})
    get_filename_component(FNAME "${SHADER}" NAME)
    configure_file(
        "${SHADER}"
        "${CMAKE_CURRENT_BINARY_DIR}/${FNAME}"
        COPYONLY
    )
endforeach()

add_custom_target(Shaders ALL)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    SHADER_DIR="${CMAKE_CURRENT_BINARY_DIR}"
)
