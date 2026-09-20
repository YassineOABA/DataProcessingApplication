module;

#include <string>
#include <unordered_map>
#include <vector>

export module domain;

export class DataRecord {
public:
    DataRecord() = default;
    explicit DataRecord(std::unordered_map<std::string, std::string> values)
        : values_(std::move(values)) {}

    void setValue(const std::string& key, const std::string& value) {
        values_[key] = value;
    }

    std::string getValue(const std::string& key) const {
        auto it = values_.find(key);
        if (it != values_.end()) {
            return it->second;
        }
        return {};
    }

    bool hasValue(const std::string& key) const {
        return values_.find(key) != values_.end();
    }

    const std::unordered_map<std::string, std::string>& values() const noexcept {
        return values_;
    }

    std::vector<std::string> keys() const {
        std::vector<std::string> result;
        result.reserve(values_.size());
        for (const auto& [key, value] : values_) {
            (void)value;
            result.push_back(key);
        }
        return result;
    }

private:
    std::unordered_map<std::string, std::string> values_;
};

export class Dataset {
public:
    Dataset() = default;
    explicit Dataset(const std::vector<DataRecord>& records)
        : records_(records) {}

    void addRecord(const DataRecord& record) {
        records_.push_back(record);
    }

    std::vector<DataRecord>& records() {
        return records_;
    }

    const std::vector<DataRecord>& records() const {
        return records_;
    }

    std::size_t size() const {
        return records_.size();
    }

    void clear() {
        records_.clear();
    }

    void setMetadata(const std::string& key, const std::string& value) {
        metadata_[key] = value;
    }

    std::string getMetadata(const std::string& key) const {
        auto it = metadata_.find(key);
        if (it != metadata_.end()) {
            return it->second;
        }
        return {};
    }

    const std::unordered_map<std::string, std::string>& metadata() const noexcept {
        return metadata_;
    }

private:
    std::vector<DataRecord> records_;
    std::unordered_map<std::string, std::string> metadata_;
};

export class DataSource {
public:
    DataSource() = default;
    explicit DataSource(const std::string& path, const std::string& type = "csv")
        : path_(path), type_(type) {}

    void setPath(const std::string& path) {
        path_ = path;
    }

    std::string path() const {
        return path_;
    }

    void setType(const std::string& type) {
        type_ = type;
    }

    std::string type() const {
        return type_;
    }

private:
    std::string path_;
    std::string type_;
};
