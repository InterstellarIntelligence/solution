#include "puzzle/resonance_puzzle.hpp"
#include <algorithm>
#include <cctype>
#include <gtest/gtest.h>
#include <nlohmann/json.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>

using json = nlohmann::json;
namespace fs = std::filesystem;

// -------------------------------------------
// YOU SHOULD NOT MODIFY ANYTHING IN THIS FILE
// -------------------------------------------

// --------------------------------------------------
// Data-driven tests from JSON
// --------------------------------------------------

namespace {
    ConstraintPtr create_constraint(const json& j) {
        std::string type = j.at("type").get<std::string>();
        if (type == "AllDifferent") {
            return std::make_shared<AllDifferent>(j.at("crystals").get<std::vector<Crystal>>());
        } else if (type == "Equality") {
            return std::make_shared<Equality>(j.at("crystals").get<std::vector<Crystal>>(), j.at("value").get<double>());
        } else if (type == "Adjacent") {
            return std::make_shared<Adjacent>(j.at("a").get<Crystal>(), j.at("b").get<Crystal>());
        } else if (type == "Greater") {
            return std::make_shared<Greater>(j.at("a").get<Crystal>(), j.at("b").get<Crystal>());
        } else if (type == "Parity") {
            return std::make_shared<Parity>(j.at("c").get<Crystal>(), j.at("is_even").get<bool>());
        }
        throw std::runtime_error("Unknown constraint type: " + type);
    }

    struct PuzzleTestData {
        Puzzle puzzle;
        bool expected_solution;
    };

    PuzzleTestData load_puzzle(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open file: " + filename);
        }
        json j;
        file >> j;

        std::vector<Crystal> crystals = j.at("crystals").get<std::vector<Crystal>>();
        std::vector<double> domain = j.at("domain").get<std::vector<double>>();
        std::vector<ConstraintPtr> constraints;
        for (const auto& c_json : j.at("constraints")) {
            constraints.push_back(create_constraint(c_json));
        }

        bool expected = true;
        if (j.contains("expected_solution")) {
            expected = j.at("expected_solution").get<bool>();
        }

        return {Puzzle{crystals, domain, constraints}, expected};
    }

    std::vector<std::string> get_test_files() {
        std::vector<std::string> files;
        // Search in a few likely locations
        std::vector<fs::path> search_paths = { "test_puzzle", "../test_puzzle", "../../test_puzzle", "tests", "../tests", "../../tests" };
        for (const auto& p : search_paths) {
            if (fs::exists(p) && fs::is_directory(p)) {
                for (const auto& entry : fs::directory_iterator(p)) {
                    if (entry.path().extension() == ".json") {
                        files.push_back(entry.path().string());
                    }
                }
                if (!files.empty()) return files;
            }
        }
        return files;
    }
}

class PuzzleJsonTest : public testing::TestWithParam<std::string> {};

TEST_P(PuzzleJsonTest, SolveAndVerify) {
    std::string filename = GetParam();
    
    auto [puzzle, expected_solution] = load_puzzle(filename);
    auto result = solve_puzzle(puzzle);

    bool solved = result.has_value();
    ASSERT_EQ(solved, expected_solution) 
        << "\n[ FAIL ] Puzzle file: " << filename 
        << "\n[ DETAIL ] Expected: " << (expected_solution ? "SOLVABLE" : "UNSOLVABLE")
        << "\n[ DETAIL ] Actual:   " << (solved ? "SOLVED" : "NOT SOLVED")
        << "\n[ INFO ] Check the constraints and domain in the JSON file.";

    if (solved) {
        EXPECT_TRUE(puzzle.is_complete(*result)) 
            << "\n[ ERROR ] Result for " << filename << " is incomplete!";
        EXPECT_TRUE(puzzle.is_consistent(*result)) 
            << "\n[ ERROR ] Result for " << filename << " is inconsistent with constraints!";
    }
}

INSTANTIATE_TEST_SUITE_P(
    JsonTests,
    PuzzleJsonTest,
    testing::ValuesIn(get_test_files()),
    [](const testing::TestParamInfo<std::string>& info) {
        fs::path p(info.param);
        std::string name = p.stem().string();
        // GTest names must be alphanumeric
        for (char &c : name) {
            if (!std::isalnum(static_cast<unsigned char>(c))) {
                c = '_';
            }
        }
        return name;
    }
);
