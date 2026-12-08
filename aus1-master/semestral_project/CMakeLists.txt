add_executable(semestral_project)

target_sources(semestral_project PRIVATE
    main.cpp
    TerritorialUnit.cpp
    District.cpp
    Loader.cpp
)

target_link_libraries(semestral_project PRIVATE ds heap-monitor)

set_target_properties(semestral_project PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

# Analyzer pre hash tabulku
add_executable(hash_table_analyzer
    analyzer/HashTableAnalyzer.cpp
    analyzer/MainAnalyzer.cpp
    ../complexities/complexity_analyzer.cpp 
)

target_include_directories(hash_table_analyzer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../complexities
)

target_link_libraries(hash_table_analyzer PRIVATE ds)

set_target_properties(hash_table_analyzer PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)