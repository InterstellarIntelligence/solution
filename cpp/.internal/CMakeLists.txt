cmake_minimum_required(VERSION 3.16)

project(interstellar-intelligence)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Source root is one level up
set(SOURCE_ROOT ${CMAKE_SOURCE_DIR}/..)

# Add .internal directory to library search path
link_directories(${CMAKE_SOURCE_DIR})

# Find required packages
find_package(GTest CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(Boost CONFIG REQUIRED COMPONENTS system)

# Output directory for executables
set(INTERNAL_DIR ${CMAKE_SOURCE_DIR})
file(MAKE_DIRECTORY ${INTERNAL_DIR})

# Agent target - only create if all required files exist
if(EXISTS ${SOURCE_ROOT}/navigation/agent.cpp AND 
   EXISTS ${SOURCE_ROOT}/navigation/server.cpp AND
   EXISTS ${INTERNAL_DIR}/agent_main.cpp)
    add_executable(agent
        ${SOURCE_ROOT}/navigation/agent.cpp
        ${SOURCE_ROOT}/navigation/server.cpp
        ${INTERNAL_DIR}/agent_main.cpp
    )
    target_include_directories(agent PRIVATE ${SOURCE_ROOT}/navigation)
    target_link_libraries(agent PRIVATE
        Boost::system
        nlohmann_json::nlohmann_json
    )
    
    # Post-build: copy executable to .internal directory
    add_custom_command(TARGET agent POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:agent> ${INTERNAL_DIR}/
        COMMENT "Copying agent to .internal directory"
    )
    message(STATUS "Agent target configured")
else()
    message(STATUS "Skipping agent target - required files not found")
endif()

# Encoding target - only create if all required files exist
if(EXISTS ${SOURCE_ROOT}/navigation/action_encodings.cpp AND
   EXISTS ${SOURCE_ROOT}/navigation/test.cpp)
    add_executable(encodings 
        ${SOURCE_ROOT}/navigation/action_encodings.cpp
        ${SOURCE_ROOT}/navigation/test.cpp
    )
    target_include_directories(encodings PRIVATE ${SOURCE_ROOT}/navigation)
    target_link_libraries(encodings PRIVATE 
        GTest::gtest
        GTest::gtest_main
        nlohmann_json::nlohmann_json
    )
    
    # Post-build: copy executable to .internal directory
    add_custom_command(TARGET encodings POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:encodings> ${INTERNAL_DIR}/
        COMMENT "Copying encodings to .internal directory"
    )
    message(STATUS "Encodings target configured")
else()
    message(STATUS "Skipping encodings target - required files not found")
endif()

# Puzzle target - only create if all required files exist
if(EXISTS ${SOURCE_ROOT}/puzzle/resonance_puzzle.cpp AND
   EXISTS ${SOURCE_ROOT}/puzzle/resonance_components.cpp AND
   EXISTS ${SOURCE_ROOT}/puzzle/test.cpp)
    add_executable(puzzle
        ${SOURCE_ROOT}/puzzle/resonance_puzzle.cpp
        ${SOURCE_ROOT}/puzzle/resonance_components.cpp
        ${SOURCE_ROOT}/puzzle/test.cpp
    )
    target_include_directories(puzzle PRIVATE ${SOURCE_ROOT})
    target_link_libraries(puzzle PRIVATE 
        GTest::gtest
        GTest::gtest_main
        nlohmann_json::nlohmann_json
    )
    
    # Post-build: copy executable to .internal directory
    add_custom_command(TARGET puzzle POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:puzzle> ${INTERNAL_DIR}/
        COMMENT "Copying puzzle to .internal directory"
    )
    message(STATUS "Puzzle target configured")
else()
    message(STATUS "Skipping puzzle target - required files not found")
endif()
