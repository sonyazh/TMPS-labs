#pragma once

#include <optional>
#include <string>
#include <vector>

struct LegacyCsvRecord {
    int id;
    std::string title;
    std::string status;
    std::string access;
    std::string shelf;
};

class LegacyCsvCatalogue {
public:
    explicit LegacyCsvCatalogue(const std::string& filePath);

    const std::vector<LegacyCsvRecord>& readRecords() const;
    std::optional<LegacyCsvRecord> findRecord(int id) const;
    void insertRecord(const LegacyCsvRecord& record);
    bool replaceRecord(const LegacyCsvRecord& updatedRecord);

private:
    static std::vector<std::string> splitCsvLine(const std::string& line,
                                                  int lineNumber);
    static LegacyCsvRecord parseRecord(const std::string& line, int lineNumber);

    std::vector<LegacyCsvRecord> records_;
};
