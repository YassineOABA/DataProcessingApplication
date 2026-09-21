module;

#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

// File and stream abstractions for CSV-based input/output operations.
// The reader and writer keep the application decoupled from the business logic
// and make the processing pipeline easy to test and extend.
export module io;

import domain;
import utils;

// Reads a CSV file into a Dataset instance.
// The first row is interpreted as the header and each subsequent row becomes a
// DataRecord with key/value entries.
export class CSVReader {
public:
    static Dataset readFile(const std::string& path) {
        std::ifstream input(path);
        if (!input.is_open()) {
            throw std::runtime_error("Unable to open file: " + path);
        }

        std::string line;
        if (!std::getline(input, line)) {
            return Dataset{};
        }

        const auto headers = StringUtility::split(line, ',');
        Dataset dataset;
        dataset.setMetadata("source", path);

        while (std::getline(input, line)) {
            if (line.empty()) {
                continue;
            }

            const auto values = StringUtility::split(line, ',');
            DataRecord record;
            for (std::size_t i = 0; i < headers.size() && i < values.size(); ++i) {
                record.setValue(StringUtility::trim(headers[i]), StringUtility::trim(values[i]));
            }
            dataset.addRecord(record);
        }

        return dataset;
    }
};

// Writes a Dataset back to CSV format, preserving field order from the first
// record in the collection.
export class CSVWriter {
public:
    static void writeFile(const std::string& path, const Dataset& dataset) {
        std::ofstream output(path);
        if (!output.is_open()) {
            throw std::runtime_error("Unable to create file: " + path);
        }

        if (dataset.size() == 0) {
            return;
        }

        const auto& firstRecord = dataset.records().front();
        std::vector<std::string> keys = firstRecord.keys();
        for (std::size_t i = 0; i < keys.size(); ++i) {
            if (i > 0) {
                output << ',';
            }
            output << keys[i];
        }
        output << '\n';

        for (const auto& record : dataset.records()) {
            for (std::size_t i = 0; i < keys.size(); ++i) {
                if (i > 0) {
                    output << ',';
                }
                output << record.getValue(keys[i]);
            }
            output << '\n';
        }
    }
};
