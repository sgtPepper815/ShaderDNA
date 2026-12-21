#include "GenomeStorage.h"

#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <string>

namespace
{
// every test gets its own folder in the temp directory, so tests never
// touch the real genomes folder and can't get in each other's way
class GenomeStorageTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        const std::string testName = ::testing::UnitTest::GetInstance()->current_test_info()->name();
        directory = std::filesystem::temp_directory_path() / "ShaderDNATests" / testName;

        std::filesystem::remove_all(directory); // leftovers from an aborted run
        std::filesystem::create_directories(directory);
    }

    void TearDown() override
    {
        std::error_code error; // cleanup must not throw
        std::filesystem::remove_all(directory, error);
    }

    // writes text as it is, to simulate files that were edited by hand
    std::filesystem::path writeFile(const std::string& name, const std::string& content) const
    {
        const std::filesystem::path path = directory / name;
        std::ofstream(path) << content;
        return path;
    }

    std::filesystem::path directory;
};
} // namespace

TEST_F(GenomeStorageTest, SavedGenomeLoadsWithSameValues)
{
    // unusual values instead of the defaults, otherwise the test
    // would also pass if load ignored the file and returned DNA{}
    DNA original;
    original.frequency = 12.345f;
    original.distortion = 2.1f;
    original.speed = 4.75f;
    original.colorA = {0.1f, 0.2f, 0.3f};
    original.colorB = {0.9f, 0.8f, 0.7f};

    // the subfolder does not exist yet, save has to create it
    const std::filesystem::path path = directory / "subfolder" / "genome.json";

    ASSERT_TRUE(GenomeStorage::save(original, path));

    const auto loaded = GenomeStorage::load(path);

    ASSERT_TRUE(loaded.has_value());
    // exact comparison works: JSON stores enough digits to restore the same float
    EXPECT_EQ(*loaded, original);
}

TEST_F(GenomeStorageTest, BrokenOrMissingFilesAreRejected)
{
    EXPECT_FALSE(GenomeStorage::load(directory / "doesNotExist.json").has_value());
    EXPECT_FALSE(GenomeStorage::load(writeFile("broken.json", R"({"frequency": 10,)")).has_value());
    EXPECT_FALSE(GenomeStorage::load(writeFile("notAnObject.json", "[1, 2, 3, 4, 5]")).has_value());
    EXPECT_FALSE(GenomeStorage::load(writeFile("wrongType.json", R"({"frequency": "hello"})")).has_value());
    EXPECT_FALSE(GenomeStorage::load(writeFile("shortColor.json", R"({"colorA": [1, 0]})")).has_value());
}

TEST_F(GenomeStorageTest, OutOfRangeValuesAreRejected)
{
    EXPECT_FALSE(GenomeStorage::load(writeFile("frequency.json", R"({"frequency": 500})")).has_value());
    EXPECT_FALSE(GenomeStorage::load(writeFile("color.json", R"({"colorB": [0.5, 2.0, 0.5]})")).has_value());
}

TEST_F(GenomeStorageTest, MissingFieldsKeepDefaults)
{
    const auto loaded = GenomeStorage::load(writeFile("partial.json", R"({"frequency": 10})"));

    ASSERT_TRUE(loaded.has_value());

    DNA expected;
    expected.frequency = 10.0f;
    EXPECT_EQ(*loaded, expected);
}

TEST_F(GenomeStorageTest, ListContainsOnlyJsonFilesNewestFirst)
{
    writeFile("genome_2026-12-20_10-00-00.json", "{}");
    writeFile("genome_2026-12-21_10-00-00.json", "{}");
    writeFile("notes.txt", "not a genome");
    std::filesystem::create_directories(directory / "folder.json"); // a folder, not a file

    const auto files = GenomeStorage::listGenomeFiles(directory);

    ASSERT_EQ(files.size(), 2u);
    EXPECT_EQ(files[0].filename(), "genome_2026-12-21_10-00-00.json");
    EXPECT_EQ(files[1].filename(), "genome_2026-12-20_10-00-00.json");
}

TEST_F(GenomeStorageTest, MissingFolderGivesEmptyList)
{
    EXPECT_TRUE(GenomeStorage::listGenomeFiles(directory / "doesNotExist").empty());
}