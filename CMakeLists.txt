cmake_minimum_required(VERSION 3.25)
project(GTA6_RESEARCH C)

add_executable(GTA6_RESEARCH src/main.c)
set_target_properties(GTA6_RESEARCH PROPERTIES C_STANDARD 17 C_EXTENSIONS ON)
target_compile_options(GTA6_RESEARCH PRIVATE -Wall -Wextra -Werror)
xsdk_add_xex(GTA6_RESEARCH
    TITLE_ID 0x47564131
    NAME "GTA6 Research"
    VERSION 0.1.0.0
)
