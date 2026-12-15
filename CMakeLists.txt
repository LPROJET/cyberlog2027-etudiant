cmake_minimum_required(VERSION 3.16)
project(CyberLog LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Avertissements du compilateur : on vise zéro avertissement (règle de la Definition of Done)
if(MSVC)
  add_compile_options(/W4 /utf-8)
else()
  add_compile_options(-Wall -Wextra)
endif()

# --- Bibliothèque : tout le code métier ---
# Une story = un fichier .cpp dans src/ : CMake les trouve tout seul, il n'y a rien à ajouter ici.
# (CONFIGURE_DEPENDS : CMake revoit la liste à chaque compilation.)
find_package(Threads REQUIRED)   # nécessaire pour std::thread (US-13, US-14)
file(GLOB SOURCES_METIER CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
add_library(cyberlog_lib ${SOURCES_METIER})
target_include_directories(cyberlog_lib PUBLIC src)
target_link_libraries(cyberlog_lib PUBLIC Threads::Threads)
if(WIN32)
  target_link_libraries(cyberlog_lib PUBLIC ws2_32)   # Winsock : sockets sous Windows (US-14)
endif()

# --- Programmes : un fichier de app/ ou outils/ = un exécutable du même nom ---
#   app/main.cpp      -> cyberlog (le programme principal)
#   app/serveur.cpp   -> serveur (US-14)
#   outils/*.cpp      -> generateur, banc_essai, demo_threads, client, rafale
file(GLOB SOURCES_OUTILS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/outils/*.cpp)
foreach(source ${SOURCES_OUTILS})
  get_filename_component(nom ${source} NAME_WE)
  add_executable(${nom} ${source})
  target_link_libraries(${nom} cyberlog_lib)
endforeach()

if(EXISTS ${CMAKE_SOURCE_DIR}/app/main.cpp)
  add_executable(cyberlog app/main.cpp)
  target_link_libraries(cyberlog cyberlog_lib)
endif()

if(EXISTS ${CMAKE_SOURCE_DIR}/app/serveur.cpp)
  add_executable(serveur app/serveur.cpp)
  target_link_libraries(serveur cyberlog_lib)
  # Le même serveur SANS mutex : pour voir une data race (fiche d'expérience, séances S3 bis et S4).
  add_executable(serveur_sans_mutex app/serveur.cpp)
  target_compile_definitions(serveur_sans_mutex PRIVATE SANS_MUTEX)
  target_link_libraries(serveur_sans_mutex cyberlog_lib)
endif()

# --- Documentation Doxygen : cmake --build build --target doc ---
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
  add_custom_target(doc
    COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_SOURCE_DIR}/Doxyfile
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Génération de la documentation Doxygen dans docs/doxygen/html")
endif()

# --- Tests automatiques ---
enable_testing()
# Tous les fichiers tests/test_*.cpp sont compilés : une branche de story AJOUTE son fichier de tests.
file(GLOB FICHIERS_DE_TESTS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tests/test_*.cpp)
add_executable(tests_unitaires tests/main_tests.cpp ${FICHIERS_DE_TESTS})
target_include_directories(tests_unitaires PRIVATE tests)
target_link_libraries(tests_unitaires cyberlog_lib)
target_compile_definitions(tests_unitaires PRIVATE DATA_DIR="${CMAKE_SOURCE_DIR}/data")
# Livraison : -DTESTS_STRICTS=ON refuse les tests « en attente » (utilisé par la release, tag vX.Y.Z).
option(TESTS_STRICTS "Refuser les tests en attente" OFF)
if(TESTS_STRICTS)
  add_test(NAME tests_unitaires COMMAND tests_unitaires --strict)
else()
  add_test(NAME tests_unitaires COMMAND tests_unitaires)
endif()
