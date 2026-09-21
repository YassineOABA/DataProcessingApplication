module;

#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

// Application orchestration for the data-processing workflow.
// This module wires together the input layer, transformation services, and final
// output generation into a single command-line application.
export module app;

import domain;
import io;
import services;
import utils;

namespace {
// Parses CLI flags used to customize filtering, sorting, and output behavior.
std::unordered_map<std::string, std::string> parseOptions(int argc, char* argv[]) {
    std::unordered_map<std::string, std::string> options;
    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--filter-field" && i + 1 < argc) {
            options["filter_field"] = argv[++i];
        } else if (arg == "--filter-value" && i + 1 < argc) {
            options["filter_value"] = argv[++i];
        } else if (arg == "--sort-field" && i + 1 < argc) {
            options["sort_field"] = argv[++i];
        } else if (arg == "--output" && i + 1 < argc) {
            options["output"] = argv[++i];
        } else if (arg == "--help") {
            options["help"] = "true";
        }
    }
    return options;
}
}

// Executes the full data-processing pipeline for a source file.
export class ProcessRunner {
public:
    static Dataset runPipeline(const std::string& sourcePath,
                              const std::string& filterField = "",
                              const std::string& filterValue = "",
                              const std::string& sortField = "age") {
        Dataset dataset = CSVReader::readFile(sourcePath);

        Cleaner cleaner;
        Normalizer normalizer;
        MissingValueHandler missingValueHandler("N/A");
        DuplicateRemover duplicateRemover;
        Validator validator;
        Sorter sorter(sortField);
        StatisticsCollector statisticsCollector;
        Aggregator aggregator;

        cleaner.process(dataset);
        missingValueHandler.process(dataset);
        duplicateRemover.process(dataset);
        normalizer.process(dataset);
        validator.process(dataset);
        sorter.process(dataset);

        if (!filterField.empty() && !filterValue.empty()) {
            Filter filter(filterField, filterValue);
            filter.process(dataset);
        }

        statisticsCollector.process(dataset);

        dataset.setMetadata("record_count", std::to_string(dataset.size()));
        dataset.setMetadata("average_salary", std::to_string(aggregator.averageSalary(dataset)));
        dataset.setMetadata("invalid_records", dataset.getMetadata("invalid_records"));
        dataset.setMetadata("salary_total", dataset.getMetadata("salary_total"));
        dataset.setMetadata("salary_min", dataset.getMetadata("salary_min"));
        dataset.setMetadata("salary_max", dataset.getMetadata("salary_max"));
        dataset.setMetadata("salary_average", dataset.getMetadata("salary_average"));
        return dataset;
    }
};

// Application entry-point wrapper that handles command-line invocation.
export class AppController {
public:
    int run(int argc, char* argv[]) {
        if (argc < 2) {
            std::cerr << "Usage: data_processing_app <input.csv> [output.csv] [--filter-field city --filter-value paris --sort-field age]" << std::endl;
            return 1;
        }

        const std::unordered_map<std::string, std::string> options = parseOptions(argc, argv);
        if (options.count("help") > 0) {
            std::cout << "Usage: data_processing_app <input.csv> [output.csv] [--filter-field city --filter-value paris --sort-field age]\n"
                         << "Options:\n"
                         << "  --filter-field <field>   Filter records by a specific column\n"
                         << "  --filter-value <value>   Value used for filtering\n"
                         << "  --sort-field <field>     Sort rows by a field before export\n"
                         << "  --output <path>          Write processed data to a custom output file\n";
            return 0;
        }

        try {
            const std::string sourcePath = argv[1];
            const std::string outputPath = options.count("output") > 0 ? options.at("output") : (argc > 2 && std::string(argv[2]) != "--filter-field" && std::string(argv[2]) != "--filter-value" && std::string(argv[2]) != "--sort-field" && std::string(argv[2]) != "--output" ? argv[2] : "processed_data.csv");
            const std::string filterField = options.count("filter_field") > 0 ? options.at("filter_field") : "";
            const std::string filterValue = options.count("filter_value") > 0 ? options.at("filter_value") : "";
            const std::string sortField = options.count("sort_field") > 0 ? options.at("sort_field") : "age";

            Logger::logInfo("Starting data processing pipeline...");

            const Dataset dataset = ProcessRunner::runPipeline(sourcePath, filterField, filterValue, sortField);
            CSVWriter::writeFile(outputPath, dataset);

            Logger::logInfo("Processed records: " + std::to_string(dataset.size()));
            Logger::logInfo("Average salary: " + dataset.getMetadata("average_salary"));
            Logger::logInfo("Minimum salary: " + dataset.getMetadata("salary_min"));
            Logger::logInfo("Maximum salary: " + dataset.getMetadata("salary_max"));
            Logger::logInfo("Invalid records: " + dataset.getMetadata("invalid_records"));

            for (const auto& record : dataset.records()) {
                std::cout << "Record: ";
                for (const auto& [key, value] : record.values()) {
                    std::cout << key << "=" << value << " ";
                }
                std::cout << std::endl;
            }

            Logger::logInfo("Pipeline completed successfully.");
            return 0;
        } catch (const std::exception& ex) {
            Logger::logError(ex.what());
            return 1;
        }
    }
};
