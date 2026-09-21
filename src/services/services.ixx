module;

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

export module services;

import domain;

export class IAlgorithm {
public:
    virtual ~IAlgorithm() = default;
    virtual void process(Dataset& dataset) = 0;
    virtual std::string name() const = 0;
};

export class Cleaner : public IAlgorithm {
public:
    void process(Dataset& dataset) override {
        for (auto& record : dataset.records()) {
            for (const auto& [key, value] : record.values()) {
                std::string cleaned = value;
                while (!cleaned.empty() && (cleaned.front() == ' ' || cleaned.front() == '\t' || cleaned.front() == '\n' || cleaned.front() == '\r')) {
                    cleaned.erase(cleaned.begin());
                }
                while (!cleaned.empty() && (cleaned.back() == ' ' || cleaned.back() == '\t' || cleaned.back() == '\n' || cleaned.back() == '\r')) {
                    cleaned.pop_back();
                }
                record.setValue(key, cleaned);
            }
        }
    }

    std::string name() const override {
        return "Cleaner";
    }
};

export class Normalizer : public IAlgorithm {
public:
    void process(Dataset& dataset) override {
        for (auto& record : dataset.records()) {
            for (const auto& [key, value] : record.values()) {
                if (key == "name") {
                    record.setValue(key, value);
                }
                if (key == "city") {
                    std::string city = value;
                    std::transform(city.begin(), city.end(), city.begin(), [](unsigned char ch) {
                        return static_cast<char>(std::tolower(ch));
                    });
                    record.setValue(key, city);
                }
            }
        }
    }

    std::string name() const override {
        return "Normalizer";
    }
};

export class Validator : public IAlgorithm {
public:
    explicit Validator(std::vector<std::string> requiredFields = {"name", "age", "salary", "city"})
        : requiredFields_(std::move(requiredFields)) {}

    void process(Dataset& dataset) override {
        int invalidCount = 0;
        for (auto& record : dataset.records()) {
            bool valid = true;
            for (const auto& field : requiredFields_) {
                if (!record.hasValue(field) || record.getValue(field).empty()) {
                    valid = false;
                    break;
                }
            }

            if (!valid) {
                ++invalidCount;
            }
        }
        dataset.setMetadata("invalid_records", std::to_string(invalidCount));
    }

    std::string name() const override {
        return "Validator";
    }

private:
    std::vector<std::string> requiredFields_;
};

export class Filter : public IAlgorithm {
public:
    explicit Filter(std::string field = "city", std::string value = "paris")
        : field_(std::move(field)), value_(std::move(value)) {}

    void process(Dataset& dataset) override {
        std::vector<DataRecord> filtered;
        for (const auto& record : dataset.records()) {
            if (record.getValue(field_) == value_) {
                filtered.push_back(record);
            }
        }
        dataset = Dataset(filtered);
    }

    std::string name() const override {
        return "Filter";
    }

private:
    std::string field_;
    std::string value_;
};

export class Sorter : public IAlgorithm {
public:
    explicit Sorter(std::string field = "age")
        : field_(std::move(field)) {}

    void process(Dataset& dataset) override {
        std::sort(dataset.records().begin(), dataset.records().end(), [this](const DataRecord& lhs, const DataRecord& rhs) {
            const auto left = lhs.getValue(field_);
            const auto right = rhs.getValue(field_);
            try {
                return std::stod(left) < std::stod(right);
            } catch (const std::exception&) {
                return left < right;
            }
        });
    }

    std::string name() const override {
        return "Sorter";
    }

private:
    std::string field_;
};

export class MissingValueHandler : public IAlgorithm {
public:
    explicit MissingValueHandler(std::string replacement = "N/A")
        : replacement_(std::move(replacement)) {}

    void process(Dataset& dataset) override {
        for (auto& record : dataset.records()) {
            for (const auto& [key, value] : record.values()) {
                if (value.empty()) {
                    record.setValue(key, replacement_);
                }
            }
        }
    }

    std::string name() const override {
        return "MissingValueHandler";
    }

private:
    std::string replacement_;
};

export class DuplicateRemover : public IAlgorithm {
public:
    void process(Dataset& dataset) override {
        std::vector<DataRecord> uniqueRecords;
        std::vector<std::string> signatures;

        for (const auto& record : dataset.records()) {
            std::string signature;
            for (const auto& [key, value] : record.values()) {
                signature += key + "=" + value + ";";
            }

            if (std::find(signatures.begin(), signatures.end(), signature) == signatures.end()) {
                uniqueRecords.push_back(record);
                signatures.push_back(signature);
            }
        }

        dataset = Dataset(uniqueRecords);
    }

    std::string name() const override {
        return "DuplicateRemover";
    }
};

export class StatisticsCollector : public IAlgorithm {
public:
    void process(Dataset& dataset) override {
        double sum = 0.0;
        double minValue = std::numeric_limits<double>::max();
        double maxValue = std::numeric_limits<double>::lowest();
        int validCount = 0;

        for (const auto& record : dataset.records()) {
            const auto salary = record.getValue("salary");
            if (salary.empty()) {
                continue;
            }
            try {
                const double value = std::stod(salary);
                sum += value;
                minValue = std::min(minValue, value);
                maxValue = std::max(maxValue, value);
                ++validCount;
            } catch (const std::exception&) {
            }
        }

        dataset.setMetadata("salary_total", validCount == 0 ? "0" : std::to_string(sum));
        dataset.setMetadata("salary_min", validCount == 0 ? "0" : std::to_string(minValue));
        dataset.setMetadata("salary_max", validCount == 0 ? "0" : std::to_string(maxValue));
        dataset.setMetadata("salary_average", validCount == 0 ? "0" : std::to_string(sum / validCount));
    }

    std::string name() const override {
        return "StatisticsCollector";
    }
};

export class Aggregator : public IAlgorithm {
public:
    void process(Dataset& dataset) override {
        (void)dataset;
    }

    std::string name() const override {
        return "Aggregator";
    }

    double averageSalary(const Dataset& dataset) const {
        double total = 0.0;
        int count = 0;

        for (const auto& record : dataset.records()) {
            const auto salary = record.getValue("salary");
            if (salary.empty()) {
                continue;
            }
            try {
                total += std::stod(salary);
                ++count;
            } catch (const std::exception&) {
            }
        }

        if (count == 0) {
            return 0.0;
        }

        return total / count;
    }

    int totalRecords(const Dataset& dataset) const {
        return static_cast<int>(dataset.size());
    }
};
