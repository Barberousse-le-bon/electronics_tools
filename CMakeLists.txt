
cmake_minimum_required(VERSION 3.13)

# Configuration du langage
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Configuration Raspberry Pi Pico
set(PICO_BOARD pico_w CACHE STRING "Board type")

# Import du Pico SDK (avant project())
include(pico_sdk_import.cmake)

project(electronics_tool C CXX ASM)

# Initialisation du SDK
pico_sdk_init()

# Exécutable principal
add_executable(electronics_tool
    main.c
    app/app.c
)

target_compile_options(electronics_tool PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wshadow
)

# Nom et version du programme
pico_set_program_name(electronics_tool "electronics_tool")
pico_set_program_version(electronics_tool "0.1")

# Configuration des sorties série
pico_enable_stdio_uart(electronics_tool 0)
pico_enable_stdio_usb(electronics_tool 1)

# Bibliothèques nécessaires
target_link_libraries(electronics_tool
    pico_stdlib
)

# Répertoires contenant les headers
target_include_directories(electronics_tool PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
)

# Génération des fichiers UF2, HEX, etc.
pico_add_extra_outputs(electronics_tool)
