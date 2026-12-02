
add_executable(XenonClone
    "../Engine/src/EntryPoint.cpp"
    src/Ship.cpp
    src/Projectile.cpp
    src/Rusher.cpp
    src/Loner.cpp
    src/Level0.cpp
    src/enemy.cpp
 "src/XenonClone.cpp")

target_link_libraries(XenonClone PRIVATE
    engine
)

if(MSVC)
    target_compile_options(XenonClone PRIVATE /W4)
else()
    target_compile_options(XenonClone PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_target_properties(XenonClone PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:XenonClone>"
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    add_custom_command(TARGET XenonClone POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:XenonClone>/assets"
    )
endif()

if(MSVC AND ENGINE_ENABLE_ASAN)
    get_filename_component(MSVC_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    add_custom_command(TARGET XenonClone POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MSVC_BIN_DIR}/clang_rt.asan_dynamic-x86_64.dll"
            $<TARGET_FILE_DIR:XenonClone>
    )
endif()
