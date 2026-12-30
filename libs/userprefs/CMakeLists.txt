add_library(userprefs.hdll SHARED userprefs.c)

set_as_hdll(userprefs)

target_link_libraries(userprefs.hdll
    libhl
)
