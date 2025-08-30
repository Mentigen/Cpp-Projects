#include <processing.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <set>
#include <string>

class DirTest : public ::testing::Test {
protected:
    std::filesystem::path test_dir;
    std::filesystem::path subdir;

    void SetUp() override {
        test_dir = std::filesystem::temp_directory_path() / "dir_test";
        subdir = test_dir / "subdir";
        
        std::filesystem::remove_all(test_dir);
        
        std::filesystem::create_directories(test_dir);
        std::filesystem::create_directories(subdir);
        
        std::ofstream(test_dir / "file1.txt") << "test content 1";
        std::ofstream(test_dir / "file2.txt") << "test content 2";
        std::ofstream(subdir / "file3.txt") << "test content 3";
    }

    void TearDown() override {
        std::filesystem::remove_all(test_dir);
    }
};

TEST_F(DirTest, NonRecursiveMode) {
    std::set<std::string> expected_files = {
        (test_dir / "file1.txt").string(),
        (test_dir / "file2.txt").string()
    };
    
    std::set<std::string> actual_files;
    auto dir = Dir(test_dir.string().c_str(), false);
    for (const auto& path : dir) {
        if (std::filesystem::is_regular_file(path)) {
            actual_files.insert(path.string());
        }
    }
    
    EXPECT_EQ(expected_files, actual_files);
    EXPECT_EQ(actual_files.size(), 2);
}

TEST_F(DirTest, RecursiveMode) {
    std::set<std::string> expected_files = {
        (test_dir / "file1.txt").string(),
        (test_dir / "file2.txt").string(),
        (subdir / "file3.txt").string()
    };
    
    std::set<std::string> actual_files;
    auto dir = Dir(test_dir.string().c_str(), true);
    for (const auto& path : dir) {
        if (std::filesystem::is_regular_file(path)) {
            actual_files.insert(path.string());
        }
    }
    
    EXPECT_EQ(expected_files, actual_files);
    EXPECT_EQ(actual_files.size(), 3);
}

TEST_F(DirTest, FilterByExtension) {
    std::set<std::string> expected_files = {
        (test_dir / "file1.txt").string(),
        (test_dir / "file2.txt").string(),
        (subdir / "file3.txt").string()
    };
    
    std::set<std::string> actual_files;
    auto filtered_dir = Dir(test_dir.string().c_str(), true) 
        | Filter([](const std::filesystem::path& p) { return p.extension() == ".txt"; });
        
    for (const auto& path : filtered_dir) {
        actual_files.insert(path.string());
    }
    
    EXPECT_EQ(expected_files, actual_files);
    EXPECT_EQ(actual_files.size(), 3);
}

TEST_F(DirTest, InvalidDirectory) {
    std::string non_existent_dir = (test_dir / "non_existent").string();
    EXPECT_THROW(Dir(non_existent_dir.c_str(), false), std::runtime_error);
}
