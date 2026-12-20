#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>
using namespace std;

// One line of the calculator history.
struct HistoryEntry {
    string text;      // the expression exactly as the user typed it
    uint8_t mode = 0; // 0 = Infix, 1 = Postfix, 2 = Prefix
    string result;    // formatted result shown next to the expression
};

// Saves the history in a BINARY file (no Qt dependency).
// A readable copy is written next to it (same name, .txt) - it is only for looking at;
// the program always loads from the binary file.
//
// File layout (little-endian):
//   header : 4 bytes magic "EXHF" | uint8 version
//   record : uint8 mode | uint32 textLen | text bytes | uint32 resultLen | result bytes
//   (records are simply repeated until the end of the file)
class HistoryFile {
public:
    explicit HistoryFile(filesystem::path path);

    // Reads every saved record (oldest first). Returns an empty list if the file
    // does not exist or is not a valid history file. A damaged tail is ignored.
    vector<HistoryEntry> load() const;

    // Adds one record to the end of the file (creates the file + header if needed).
    bool append(const HistoryEntry& entry) const;

    // Deletes the binary file and the .txt copy. Returns true if both are gone afterwards.
    bool clear() const;

    const filesystem::path& path() const { return m_path; }
    filesystem::path textPath() const { return filesystem::path(m_path).replace_extension(".txt"); }

private:
    filesystem::path m_path;
};
