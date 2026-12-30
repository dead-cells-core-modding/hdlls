add_library(mobile.hdll SHARED mobile.c)

set_as_hdll(mobile)

target_link_libraries(mobile.hdll
    libhl
)
