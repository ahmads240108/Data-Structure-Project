#include "HistoryFile.h"

#include <fstream>
#include <system_error>
#include <utility>
using namespace std;

namespace {
constexpr char kMagic[4] = {'E', 'X', 'H', 'F'};
constexpr uint8_t kVersion = 1;
constexpr uint32_t kMaxStringLen = 4096; // sanity limit, protects against corrupt files

// Always written byte by byte so the file looks the same on every machine.
void writeU32(ostream& out, uint32_t v) {
    const unsigned char b[4] = {
        static_cast<unsigned char>(v & 0xFF),
        static_cast<unsigned char>((v >> 8) & 0xFF),
        static_cast<unsigned char>((v >> 16) & 0xFF),
        static_cast<unsigned char>((v >> 24) & 0xFF),
    };
    out.write(reinterpret_cast<const char*>(b), 4);
}

bool readU32(istream& in, uint32_t& v) {
    unsigned char b[4];
    if (!in.read(reinterpret_cast<char*>(b), 4))
        return false;
    v = static_cast<uint32_t>(b[0]) | (static_cast<uint32_t>(b[1]) << 8) |
        (static_cast<uint32_t>(b[2]) << 16) | (static_cast<uint32_t>(b[3]) << 24);
    return true;
}

void writeString(ostream& out, const string& s) {
    writeU32(out, static_cast<uint32_t>(s.size()));
    out.write(s.data(), static_cast<streamsize>(s.size()));
}

bool readString(istream& in, string& s) {
    uint32_t len = 0;
    if (!readU32(in, len) || len > kMaxStringLen)
        return false;
    s.assign(len, '\0');
    if (len > 0 && !in.read(&s[0], static_cast<streamsize>(len)))
        return false;
    return true;
}
} // namespace

HistoryFile::HistoryFile(filesystem::path path) : m_path(move(path)) {}

vector<HistoryEntry> HistoryFile::load() const {
    vector<HistoryEntry> entries;

    ifstream in(m_path, ios::binary);
    if (!in)
        return entries;

    char magic[4];
    uint8_t version = 0;
    if (!in.read(magic, 4) || !in.read(reinterpret_cast<char*>(&version), 1))
        return entries;
    if (string(magic, 4) != string(kMagic, 4) || version != kVersion)
        return entries;

    while (true) {
        HistoryEntry e;
        if (!in.read(reinterpret_cast<char*>(&e.mode), 1))
            break; // clean end of file
        if (e.mode > 2 || !readString(in, e.text) || !readString(in, e.result))
            break; // damaged / half-written record: keep what we already have
        entries.push_back(move(e));
    }
    return entries;
}

bool HistoryFile::append(const HistoryEntry& entry) const {
    // Write the header only when the file is new (or empty).
    error_code ec;
    const bool isNew = !filesystem::exists(m_path, ec) || filesystem::file_size(m_path, ec) == 0;

    ofstream out(m_path, ios::binary | ios::app);
    if (!out)
        return false;

    if (isNew) {
        out.write(kMagic, 4);
        out.write(reinterpret_cast<const char*>(&kVersion), 1);
    }
    out.write(reinterpret_cast<const char*>(&entry.mode), 1);
    writeString(out, entry.text);
    writeString(out, entry.result);
    out.flush();
    if (!out)
        return false;

    // Readable copy: one line per entry, e.g. "Infix    3 + 4 * 2  =  11"
    static const char* const modeNames[] = {"Infix   ", "Postfix ", "Prefix  "};
    ofstream txt(textPath(), ios::app);
    if (txt)
        txt << modeNames[entry.mode > 2 ? 0 : entry.mode] << entry.text << "  =  " << entry.result << '\n';
    return true;
}

bool HistoryFile::clear() const {
    error_code ec;
    filesystem::remove(m_path, ec);
    filesystem::remove(textPath(), ec);
    return !filesystem::exists(m_path, ec) && !filesystem::exists(textPath(), ec);
}
