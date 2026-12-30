add_library(bilibili.hdll SHARED bilibili.c)

set_as_hdll(bilibili)

target_link_libraries(bilibili.hdll
    libhl
)
