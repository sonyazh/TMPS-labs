#include "LegacyCsvCatalogue.h"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <stdexcept>
#include <system_error>

LegacyCsvCatalogue::LegacyCsvCatalogue(const std::string& filePath) {
    std::ifstream input(filePath);
    if (!input) {
        throw std::runtime_error("Could not open catalogue file: " + filePath);
    }

    std::string line;
    if (!std::getline(input, line) || line != "id,title,status,access,shelf") {
        throw std::runtime_error("Catalogue has an invalid or missing CSV header.");
    }

    int lineNumber = 1;
    while (std::getline(input, line)) {
        ++lineNumber;
        if (line.empty()) {
            continue;
        }
        records_.push_back(parseRecord(line, lineNumber));
    }
    if (input.bad()) {
        throw std::runtime_error("An error occurred while reading the catalogue.");
    }
}

const std::vector<LegacyCsvRecord>& LegacyCsvCatalogue::readRecords() const {
    return records_;
}

std::optional<LegacyCsvRecord> LegacyCsvCatalogue::findRecord(int id) const {
    const auto record = std::find_if(
        records_.begin(), records_.end(),
        [id](const LegacyCsvRecord& item) { return item.id == id; });
    if (record == records_.end()) {
        return std::nullopt;
    }
    return *record;
}

void LegacyCsvCatalogue::insertRecord(const LegacyCsvRecord& record) {
    records_.push_back(record);
}

bool LegacyCsvCatalogue::replaceRecord(const LegacyCsvRecord& updatedRecord) {
    const auto record = std::find_if(
        records_.begin(), records_.end(),
        [&updatedRecord](const LegacyCsvRecord& item) {
            return item.id == updatedRecord.id;
        });
    if (record == records_.end()) {
        return false;
    }
    *record = updatedRecord;
    return true;
}

std::vector<std::string> LegacyCsvCatalogue::splitCsvLine(
    const std::string& line, int lineNumber) {
    std::vector<std::string> fields;
    std::string field;
    bool insideQuotes = false;

    for (std::size_t index = 0; index < line.size(); ++index) {
        const char character = line[index];
        if (insideQuotes) {
            if (character == '"') {
                if (index + 1 < line.size() && line[index + 1] == '"') {
                    field += '"';
                    ++index;
                } else {
                    insideQuotes = false;
                }
            } else {
                field += character;
            }
        } else if (character == ',') {
            fields.push_back(field);
            field.clear();
        } else if (character == '"' && field.empty()) {
            insideQuotes = true;
        } else if (character == '"') {
            throw std::runtime_error("Unexpected quote in CSV line " +
                                     std::to_string(lineNumber) + ".");
        } else {
            field += character;
        }
    }

    if (insideQuotes) {
        throw std::runtime_error("Unclosed quote in CSV line " +
                                 std::to_string(lineNumber) + ".");
    }
    fields.push_back(field);
    return fields;
}

LegacyCsvRecord LegacyCsvCatalogue::parseRecord(const std::string& line,
                                                int lineNumber) {
    const std::vector<std::string> fields = splitCsvLine(line, lineNumber);
    if (fields.size() != 5) {
        throw std::runtime_error("Expected 5 fields in CSV line " +
                                 std::to_string(lineNumber) + ".");
    }

    int id = 0;
    const char* begin = fields[0].data();
    const char* end = begin + fields[0].size();
    const auto parsedId = std::from_chars(begin, end, id);
    if (parsedId.ec != std::errc{} || parsedId.ptr != end || id <= 0) {
        throw std::runtime_error("Invalid book ID in CSV line " +
                                 std::to_string(lineNumber) + ".");
    }
    if (fields[2] != "in" && fields[2] != "out") {
        throw std::runtime_error("Invalid status in CSV line " +
                                 std::to_string(lineNumber) + ".");
    }
    if (fields[3] != "loanable" && fields[3] != "reference") {
        throw std::runtime_error("Invalid access type in CSV line " +
                                 std::to_string(lineNumber) + ".");
    }
    if (fields[1].empty() || fields[4].empty()) {
        throw std::runtime_error("Book title and shelf must not be empty in CSV line " +
                                 std::to_string(lineNumber) + ".");
    }
    return {id, fields[1], fields[2], fields[3], fields[4]};
}
