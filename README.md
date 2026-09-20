# Data Processing Application

A C++20 modular data processing project for reading CSV datasets, cleaning values, validating required fields, sorting/filtering records, aggregating results, and exporting processed data.

## Project goals

This application demonstrates a clean layered architecture for data processing, including:

- domain data models
- reusable processing algorithms
- utilities for parsing and logging
- CSV input/output handling
- a small pipeline orchestration layer
- testable processing logic

## Project structure

- [src/domain/domain.ixx](src/domain/domain.ixx) — data classes such as DataRecord, Dataset, and DataSource
- [src/services/services.ixx](src/services/services.ixx) — algorithmic processing steps such as Cleaner, Normalizer, Validator, Filter, Sorter, and Aggregator
- [src/utils/utils.ixx](src/utils/utils.ixx) — string helpers, configuration, and logging utilities
- [src/io/io.ixx](src/io/io.ixx) — CSV reading and writing support
- [src/app/app.ixx](src/app/app.ixx) — application pipeline and main orchestration logic
- [tests/data_pipeline_test.cpp](tests/data_pipeline_test.cpp) — basic unit-style validation for the pipeline behavior
- [data/input.csv](data/input.csv) — sample dataset used for demonstration

## Features

- CSV ingestion
- trimming and cleanup of raw values
- normalization of field text values
- required-field validation
- optional record filtering by field/value
- sorting by numeric or string field
- average salary aggregation
- writing processed data to a new CSV file
- logging of processing metrics

## Build

From the project root:

```bash
cmake -S . -B build -DCMAKE_CXX_SCAN_FOR_MODULES=ON
cmake --build build
```

## Run

Basic usage:

```bash
./build/data_processing_app.exe data/input.csv
```

Custom output and filtering:

```bash
./build/data_processing_app.exe data/input.csv output.csv --filter-field city --filter-value paris --sort-field age
```

Show help:

```bash
./build/data_processing_app.exe --help
```

## Example output

The app processes the sample dataset, writes a cleaned CSV, and prints summary metrics such as the number of processed records and average salary.

## Testing

```bash
ctest --test-dir build --output-on-failure
```

## Module architecture

The project uses C++20 modules as a modular structure:

- `domain` module for data definitions
- `services` module for processing logic
- `utils` module for shared helpers
- `io` module for file operations
- `app` module for orchestration

This design keeps the code organized and makes the functionality easy to extend.

## Future enhancements

Possible additions include:

- support for JSON input files
- advanced validation rules
- multi-criteria filtering
- statistics reporting
- database-backed storage
- GUI or web interface
