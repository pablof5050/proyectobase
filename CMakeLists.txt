cmake_minimum_required(VERSION 3.20)  # un poco más moderno
project(CRUD LANGUAGES CXX)

# Usar la última versión de C++ disponible (23 en este caso)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ============================
# 1) Intentar con find_package
# ============================
find_package(MySQLClient QUIET)
find_package(MariaDB QUIET)

# Ejecutable principal
add_executable(crud
    src/main.cpp
    src/crud.cpp
)

target_include_directories(crud PRIVATE include)

if(MySQLClient_FOUND)
    message(STATUS "✅ Usando MySQLClient encontrado por CMake")
    target_link_libraries(crud PRIVATE MySQL::Client)

elseif(MariaDB_FOUND)
    message(STATUS "✅ Usando MariaDB encontrado por CMake")
    target_link_libraries(crud PRIVATE MariaDB::MariaDB)

else()
    # ===============================
    # 2) Fallback a mysql_config
    # ===============================
    find_program(MYSQL_CONFIG_EXECUTABLE NAMES mysql_config)

    if(NOT MYSQL_CONFIG_EXECUTABLE)
        message(FATAL_ERROR "❌ No se encontró MySQL ni MariaDB. Instala libmysqlclient-dev o libmariadb-dev")
    endif()

    message(STATUS "⚠️  Usando mysql_config como fallback")

    execute_process(
        COMMAND ${MYSQL_CONFIG_EXECUTABLE} --cflags
        OUTPUT_VARIABLE MYSQL_CFLAGS
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    separate_arguments(MYSQL_CFLAGS)

    execute_process(
        COMMAND ${MYSQL_CONFIG_EXECUTABLE} --libs
        OUTPUT_VARIABLE MYSQL_LIBS
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    separate_arguments(MYSQL_LIBS)

    target_include_directories(crud PRIVATE ${MYSQL_CFLAGS})
    target_link_libraries(crud PRIVATE ${MYSQL_LIBS})
endif()
