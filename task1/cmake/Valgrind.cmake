function(Memcheck target)
    if(NOT UNIX OR APPLE)
        message(STATUS "Skipping Valgrind")
        return()
    endif()
    find_program(VALGRIND_PATH valgrind)
    if (NOT VALGRIND_PATH)
        message(WARNING "Valgrind not found, skipping analysis for ${target}")
        return()
    endif()
    add_custom_target(memcheck_${target}
        COMMAND ${VALGRIND_PATH} --leak-check=full --show-leak-kinds=all
                --track-origins=yes --error-exitcode=1
                $<TARGET_FILE:${target}>
        DEPENDS ${target}
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    )
endfunction()

function(Helgrind target)
    if(NOT UNIX OR APPLE)
        message(STATUS "Skipping Helgrind")
        return()
    endif()
    find_program(VALGRIND_PATH valgrind)
    if (NOT VALGRIND_PATH)
        message(WARNING "Valgrind not found, skipping helgrind for ${target}")
        return()
    endif()
    add_custom_target(helgrind_${target}
        COMMENT "Thread-safety analysis for ${target} via Helgrind"
        COMMAND ${VALGRIND_PATH} --tool=helgrind --error-exitcode=1
                --read-var-info=yes
                $<TARGET_FILE:${target}>
        DEPENDS ${target}
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    )
endfunction()
