cmake_minimum_required(VERSION 3.20)
project(prototipo_ia VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MSVC)
    message(FATAL_ERROR "Este projeto foi feito para o MSVC no Windows.")
endif()

file(GLOB FONTES_BIBLIOTECA CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/fontes/*.cpp")
list(REMOVE_ITEM FONTES_BIBLIOTECA "${CMAKE_CURRENT_SOURCE_DIR}/fontes/principal.cpp")

add_library(nucleo_ia STATIC ${FONTES_BIBLIOTECA})
target_include_directories(nucleo_ia PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/fontes")
target_compile_definitions(nucleo_ia PUBLIC
    UNICODE _UNICODE _WIN32_WINNT=0x0A00 NOMINMAX WIN32_LEAN_AND_MEAN)
target_compile_options(nucleo_ia PRIVATE /utf-8 /W4 /permissive- /O2 /GL)
target_link_libraries(nucleo_ia PUBLIC winhttp)
set_property(TARGET nucleo_ia PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")

add_executable(prototipo_ia "${CMAKE_CURRENT_SOURCE_DIR}/fontes/principal.cpp")
target_compile_options(prototipo_ia PRIVATE /utf-8 /W4 /permissive- /O2 /GL)
target_link_options(prototipo_ia PRIVATE /LTCG /OPT:REF /OPT:ICF)
target_link_libraries(prototipo_ia PRIVATE nucleo_ia)
set_property(TARGET prototipo_ia PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/testes/testes.cpp")
    file(GLOB FONTES_TESTE CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/testes/*.cpp")
    add_executable(testes ${FONTES_TESTE})
    target_compile_options(testes PRIVATE /utf-8 /W4 /permissive- /O2 /GL)
    target_link_options(testes PRIVATE /LTCG /OPT:REF /OPT:ICF)
    target_link_libraries(testes PRIVATE nucleo_ia ws2_32)
    set_property(TARGET testes PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
    enable_testing()
    add_test(NAME testes COMMAND testes)
endif()
