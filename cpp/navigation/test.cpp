#include <gtest/gtest.h>
#include <nlohmann/json.hpp>
#include "action_encodings.hpp"
#include <fstream>
#include <filesystem>
#include <iostream>
#include <vector>
#include <string>

// -------------------------------------------
// YOU SHOULD NOT MODIFY ANYTHING IN THIS FILE
// -------------------------------------------

namespace fs = std::filesystem;
using json = nlohmann::json;

namespace {
    encodings::ActionType string_to_action_type(const std::string& type_str) {
        if (type_str == "Wait") return encodings::ActionType::Wait;
        if (type_str == "Thrust") return encodings::ActionType::Thrust;
        if (type_str == "Land") return encodings::ActionType::Land;
        if (type_str == "Takeoff") return encodings::ActionType::Takeoff;
        return encodings::ActionType::Wait;
    }

    fs::path find_test_dir() {
        fs::path current = fs::current_path();
        
        for (int i = 0; i < 4; ++i) {
            if (fs::is_directory(current / "test")) return current / "test";
            if (fs::is_directory(current / "test_encodings")) return current / "test_encodings";
            if (current.has_parent_path()) {
                current = current.parent_path();
            } else {
                break;
            }
        }
        return "";
    }

    std::vector<fs::path> get_test_files() {
        std::vector<fs::path> files;
        fs::path test_dir = find_test_dir();
        if (test_dir.empty()) {
            std::cerr << "Could not find test directory!" << std::endl;
            return files;
        }

        for (const auto& entry : fs::directory_iterator(test_dir)) {
            if (entry.path().extension() == ".json") {
                files.push_back(entry.path());
            }
        }
        return files;
    }
}

TEST(EncodingsTest, JsonTests) {
    auto test_files = get_test_files();
    ASSERT_FALSE(test_files.empty()) << "No test files found!";
    
    for (const auto& test_file : test_files) {
        std::ifstream f(test_file);
        ASSERT_TRUE(f.is_open()) << "Could not open " << test_file;
        json data = json::parse(f);

        encodings::ActionSpace space;
        for (const auto& d : data["action_space"]) {
            encodings::ActionDescrypter desc;
            desc.type = string_to_action_type(d["type"]);
            for (const auto& p : d["params"]) {
                desc.params.push_back({p["size"].get<size_t>()});
            }
            space.actions.push_back(desc);
        }

        for (const auto& test_case : data["test_cases"]) {
            encodings::Action input_action;
            input_action.type = string_to_action_type(test_case["action"]["type"]);
            input_action.params = test_case["action"]["params"].get<std::vector<int>>();

            int expected_code = test_case["expected_id"];

            int actual_code = encodings::encode_action(input_action, space);
            EXPECT_EQ(actual_code, expected_code) << "Failed encoding in " << test_file.filename() << " for action type " << test_case["action"]["type"];

            encodings::Action decoded = encodings::decode_action(expected_code, space);
            EXPECT_EQ(decoded.type, input_action.type);
            ASSERT_EQ(decoded.params.size(), input_action.params.size());
            for (size_t i = 0; i < decoded.params.size(); ++i) {
                EXPECT_EQ(decoded.params[i], input_action.params[i]) << "Param mismatch at index " << i;
            }
        }
    }
}
