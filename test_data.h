#ifndef TEST_DATA_H
#define TEST_DATA_H

#include <string>
#include <cstddef>
#include <iostream>

/**
 * Test data structure that stores a string and uses it as a label.
 * This class provides the interface required by the labelled tree library.
 */
class StringData {
public:
    StringData() : value_(""), labelled_(false) {}

    explicit StringData(const std::string& val)
        : value_(val), labelled_(false) {}

    StringData(const std::string& val, bool labelled)
        : value_(val), labelled_(labelled) {}

    // Required interface for labelled trees
    bool is_labelled() const { return labelled_; }

    std::string label() const { return value_; }

    // Setters
    void set_label(const std::string& val) { value_ = val; }
    void set_labelled(bool lab) { labelled_ = lab; }

    // Access to underlying value
    const std::string& value() const { return value_; }
    std::string& value() { return value_; }

    // Comparison operators
    bool operator==(const StringData& other) const {
        return value_ == other.value_ && labelled_ == other.labelled_;
    }

    bool operator!=(const StringData& other) const {
        return !(*this == other);
    }

    bool operator<(const StringData& other) const {
        return value_ < other.value_;
    }

private:
    std::string value_;
    bool labelled_;
};

// Stream operator for easy printing
inline std::ostream& operator<<(std::ostream& os, const StringData& data) {
    os << data.value();
    if (data.is_labelled()) {
        os << "[" << data.label() << "]";
    }
    return os;
}

#endif // TEST_DATA_H
