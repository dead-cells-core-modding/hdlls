add_library(android.hdll SHARED android.c)

set_as_hdll(android)

target_link_libraries(android.hdll
    libhl
)
