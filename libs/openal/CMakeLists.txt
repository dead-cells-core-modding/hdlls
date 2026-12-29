
    if(MSVC)
        set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /SAFESEH:NO")
    endif()

    if(WIN32)
    set(OpenAL_PATH ${INCLUDES_BASE_DIR}/openal/win-x64)
    find_library(OpenAL_LIBRARY OpenAL32 PATHS ${OpenAL_PATH}/libs/Win64)
    set(OpenAL_LIBRARY_DLL ${OpenAL_PATH}/bin/Win64/soft_oal.dll)
    set(OpenAL_INCLUDE_DIR ${OpenAL_PATH}/include)
    elseif(ANDROID)
    set(OpenAL_INCLUDE_DIR ${INCLUDES_BASE_DIR}/openal/android/include)
    set(OpenAL_LIBRARY ${INCLUDES_BASE_DIR}/openal/android/lib/arm64-v8a/libopenal.so)
    set(OpenAL_LIBRARY_DLL ${OpenAL_LIBRARY})
    else()
    find_library(OpenAL_LIBRARY openal)
    set(OpenAL_LIBRARY_DLL ${OpenAL_LIBRARY})
    set(OpenAL_INCLUDE_DIR ${HDLLS_INCLUDE}/openal/include)
    endif()

    add_library(openal.hdll SHARED openal.c)

    set_as_hdll(openal)

    target_include_directories(openal.hdll
        PRIVATE
        ${OpenAL_INCLUDE_DIR}
    )

    if(WIN32)
    target_link_libraries(openal.hdll
        libhl
        ${OpenAL_LIBRARY}
    )
    add_custom_command(
    TARGET openal.hdll POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
            ${OpenAL_LIBRARY_DLL}
            ${OUTPUT_DIR}/OpenAL32.dll
    )
    elseif(ANDROID)
    target_link_libraries(openal.hdll
        libhl
        ${OpenAL_LIBRARY}
    )
    add_custom_command(
        TARGET openal.hdll POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${OpenAL_LIBRARY_DLL}
                ${OUTPUT_DIR}/libopenal.so
    )
    else()
    target_link_libraries(openal.hdll
        libhl
    )
    hdll_copy_dependency(openal openal)
    endif()

    install(
        TARGETS
            openal.hdll
        DESTINATION ${HDLL_DESTINATION}
    )
