include_guard(GLOBAL)

function(_loga_find_valgrind out_var)
    set(${out_var} "" PARENT_SCOPE)

    if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
        message(STATUS "Valgrind: unsupported platform (${CMAKE_SYSTEM_NAME}), skipping")
        return()
    endif()

    find_program(VALGRIND_EXECUTABLE valgrind)
    if(NOT VALGRIND_EXECUTABLE)
        message(WARNING "Valgrind: 'valgrind' not found in PATH")
        return()
    endif()

    set(${out_var} "${VALGRIND_EXECUTABLE}" PARENT_SCOPE)
endfunction()

function(Memcheck target)
    _loga_find_valgrind(VG)
    if(NOT VG)
        return()
    endif()

    set(program_args ${ARGN})

    set(out_dir "${CMAKE_BINARY_DIR}/valgrind/memcheck_${target}")
    file(MAKE_DIRECTORY "${out_dir}")

    add_custom_target(memcheck_${target}
        COMMAND ${VG}
            --tool=memcheck
            --leak-check=full
            --show-leak-kinds=all
            --track-origins=yes
            --error-exitcode=1
            --log-file=${out_dir}/memcheck.log
            $<TARGET_FILE:${target}>
            ${program_args}
        DEPENDS ${target}
        WORKING_DIRECTORY "${out_dir}"
        COMMENT "Running Memcheck on ${target} (log: ${out_dir}/memcheck.log)"
        VERBATIM
        USES_TERMINAL
    )
endfunction()

function(Callgrind target)
    _loga_find_valgrind(VG)
    if(NOT VG)
        return()
    endif()

    set(program_args ${ARGN})

    find_program(CALLGRIND_ANNOTATE_EXECUTABLE callgrind_annotate)

    set(out_dir "${CMAKE_BINARY_DIR}/valgrind/callgrind_${target}")
    file(MAKE_DIRECTORY "${out_dir}")
    set(out_file "${out_dir}/callgrind.out")
    set(report_file "${out_dir}/callgrind.report")

    set(cg_cmds
        COMMAND ${VG}
            --tool=callgrind
            --dump-instr=yes
            --collect-jumps=yes
            --callgrind-out-file=${out_file}
            $<TARGET_FILE:${target}>
            ${program_args}
    )

    if(CALLGRIND_ANNOTATE_EXECUTABLE)
        list(APPEND cg_cmds
            COMMAND ${CALLGRIND_ANNOTATE_EXECUTABLE}
                --auto=yes
                --threshold=99
                ${out_file} > ${report_file}
            COMMAND ${CMAKE_COMMAND} -E echo ""
            COMMAND ${CMAKE_COMMAND} -E echo "Callgrind text report : ${report_file}"
            COMMAND ${CMAKE_COMMAND} -E echo "Callgrind raw profile : ${out_file}"
            COMMAND ${CMAKE_COMMAND} -E echo "Open in GUI with      : kcachegrind ${out_file}"
        )
    else()
        message(STATUS "Callgrind: callgrind_annotate not found, skipping text report")
        list(APPEND cg_cmds
            COMMAND ${CMAKE_COMMAND} -E echo "Callgrind raw profile: ${out_file}"
            COMMAND ${CMAKE_COMMAND} -E echo "Open in GUI with     : kcachegrind ${out_file}"
        )
    endif()

    add_custom_target(callgrind_${target}
        ${cg_cmds}
        DEPENDS ${target}
        WORKING_DIRECTORY "${out_dir}"
        COMMENT "Running Callgrind on ${target}"
        VERBATIM
        USES_TERMINAL
    )
endfunction()
