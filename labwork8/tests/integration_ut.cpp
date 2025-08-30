#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

class IntegrationTest : public ::testing::Test {
protected:
    std::filesystem::path test_dir;

    void SetUp() override {
        test_dir = std::filesystem::temp_directory_path() / "integration_test";
        
        std::filesystem::remove_all(test_dir);
        
        std::filesystem::create_directories(test_dir);
        
        std::ofstream(test_dir / "file1.txt") << "Hello world\nThis is a test\nHello again";
        std::ofstream(test_dir / "file2.txt") << "Another test\nHello world\nTesting testing";
        std::ofstream(test_dir / "file.csv") << "Name,Age,City\nJohn,30,New York\nAlice,25,London";
    }

    void TearDown() override {
        std::filesystem::remove_all(test_dir);
    }
};

TEST_F(IntegrationTest, WordFrequencyCount) {
    std::map<std::string, size_t> expected_frequency = {
        {"hello", 3},
        {"world", 2},
        {"this", 1},
        {"is", 1},
        {"a", 1},
        {"test", 2},
        {"again", 1},
        {"another", 1},
        {"testing", 2}
    };
    
    auto result = Dir(test_dir.string().c_str(), false) 
        | Filter([](const std::filesystem::path& p){ return p.extension() == ".txt"; })
        | OpenFiles()
        | Split("\n ")
        | Transform([](std::string token) { 
            std::transform(token.begin(), token.end(), token.begin(), 
                          [](unsigned char c){ return std::tolower(c); });
            return token;
        })
        | AggregateByKey(
            size_t{0}, 
            [](const std::string&, size_t& count) { ++count; },
            [](const std::string& token) { return token; }
        )
        | AsVector();
    
    for (const auto& [word, count] : result) {
        auto it = expected_frequency.find(word);
        ASSERT_TRUE(it != expected_frequency.end()) << "Unexpected word: " << word;
        ASSERT_EQ(it->second, count) << "Incorrect frequency for word: " << word;
    }
    
    for (const auto& [word, expected_count] : expected_frequency) {
        auto it = std::find_if(result.begin(), result.end(), 
            [&word](const auto& pair) { return pair.first == word; });
        ASSERT_TRUE(it != result.end()) << "Missing word: " << word;
    }
}

TEST_F(IntegrationTest, DataTransformationChain) {
    std::vector<int> input = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
    std::stringstream output;
    
    AsDataFlow(input)
        | Filter([](int x) { return x % 2 == 0; })
        | Transform([](int x) { return x * x; })
        | Transform([](int x) { return "Number: " + std::to_string(x); })
        | Write(output, '\n');
    
    ASSERT_EQ(output.str(), "Number: 4\nNumber: 16\nNumber: 36\nNumber: 64\nNumber: 100\n");
}

TEST_F(IntegrationTest, CSVProcessing) {
    std::vector<std::vector<std::string>> expected_data = {
        {"Name", "Age", "City"},
        {"John", "30", "New York"},
        {"Alice", "25", "London"}
    };
    
    auto csv_files = Dir(test_dir.string().c_str(), false) 
        | Filter([](const std::filesystem::path& p){ return p.extension() == ".csv"; })
        | OpenFiles();
        
    std::vector<std::vector<std::string>> parsed_data;
    
    for (auto& file : csv_files) {
        std::string line;
        while (std::getline(file, line)) {
            auto row = AsDataFlow(std::vector<std::string>{line}) 
                | Split(",") 
                | AsVector();
            parsed_data.push_back(row);
        }
    }
    
    ASSERT_EQ(parsed_data.size(), expected_data.size());
    for (size_t i = 0; i < expected_data.size(); ++i) {
        ASSERT_THAT(parsed_data[i], testing::ElementsAreArray(expected_data[i]));
    }
}

TEST_F(IntegrationTest, FileFilteringAndLineCount) {
    std::map<std::string, int> expected_line_counts = {
        {(test_dir / "file1.txt").string(), 3},
        {(test_dir / "file2.txt").string(), 3}
    };
    
    auto result = Dir(test_dir.string().c_str(), false)
        | Filter([](const std::filesystem::path& p){ return p.extension() == ".txt"; })
        | Transform([](const std::filesystem::path& p) {
            std::ifstream file(p);
            int line_count = 0;
            std::string line;
            while (std::getline(file, line)) {
                ++line_count;
            }
            return std::make_pair(p.string(), line_count);
        })
        | AsVector();
        
    ASSERT_EQ(result.size(), expected_line_counts.size());
    
    for (const auto& [path, count] : result) {
        auto it = expected_line_counts.find(path);
        ASSERT_TRUE(it != expected_line_counts.end());
        ASSERT_EQ(it->second, count);
    }
}
