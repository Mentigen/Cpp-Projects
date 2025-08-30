#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <vector>
#include <string>

class OpenFilesTest : public ::testing::Test {
protected:
    std::filesystem::path test_dir;
    std::vector<std::filesystem::path> file_paths;

    void SetUp() override {
        test_dir = std::filesystem::temp_directory_path() / "open_files_test";
        
        std::filesystem::remove_all(test_dir);
        
        std::filesystem::create_directories(test_dir);
        
        for (int i = 1; i <= 3; ++i) {
            auto path = test_dir / ("test_file_" + std::to_string(i) + ".txt");
            std::ofstream file(path);
            file << "Content of file " << i;
            file_paths.push_back(path);
        }
    }

    void TearDown() override {
        std::filesystem::remove_all(test_dir);
    }
};

TEST_F(OpenFilesTest, OpenAndReadMultipleFiles) {
    std::vector<std::string> expected_content = {
        "Content of file 1",
        "Content of file 2",
        "Content of file 3"
    };
    
    std::vector<std::string> actual_content;
    auto files_flow = AsDataFlow(file_paths) | OpenFiles();
    
    for (auto& file : files_flow) {
        std::string content;
        std::getline(file, content);
        actual_content.push_back(content);
    }
    
    ASSERT_THAT(actual_content, ::testing::ElementsAreArray(expected_content));
}

TEST_F(OpenFilesTest, OpenFilesWithSplit) {
    for (int i = 0; i < file_paths.size(); ++i) {
        std::ofstream file(file_paths[i], std::ios::trunc);
        file << "Line 1 of file " << (i+1) << "\n";
        file << "Line 2 of file " << (i+1) << "\n";
        file << "Line 3 of file " << (i+1);
    }
    
    auto lines = AsDataFlow(file_paths) | OpenFiles() | Split("\n") | AsVector();
    
    ASSERT_THAT(lines, ::testing::ElementsAre(
        "Line 1 of file 1", "Line 2 of file 1", "Line 3 of file 1",
        "Line 1 of file 2", "Line 2 of file 2", "Line 3 of file 2",
        "Line 1 of file 3", "Line 2 of file 3", "Line 3 of file 3"
    ));
}

TEST_F(OpenFilesTest, NonExistentFile) {
    file_paths.push_back(test_dir / "non_existent.txt");
    
    EXPECT_THROW({
        auto files_flow = AsDataFlow(file_paths) | OpenFiles();
        for (auto& file : files_flow) {
            (void)file.good();
        }
    }, std::runtime_error);
}
