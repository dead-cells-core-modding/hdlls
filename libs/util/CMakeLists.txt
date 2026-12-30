add_library(util.hdll SHARED util.c)

set_as_hdll(util)

target_link_libraries(util.hdll
    libhl
)
