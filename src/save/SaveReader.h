#ifndef SAVE_READER_H
#define SAVE_READER_H

#include <istream>
#include <string>


class SaveReader {
public:
    explicit SaveReader(std::istream& input);

    std::string read_word(const std::string& what);
    void expect_word(const std::string& expected_word);
    int read_int(int min_value, int max_value, const std::string& what);
    int read_positive_int(const std::string& what);
    bool read_bool(const std::string& what);

    [[noreturn]] void fail(const std::string& message) const;

private:
    std::istream& input_;
};

#endif