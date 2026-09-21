#include <cassert>
#include <string>

// Regression test for the core data-processing pipeline.
// This test validates that the key cleaning, normalization, and aggregation steps
// operate as expected on a small in-memory dataset.
import domain;
import services;
import io;
import utils;

int main() {
    Dataset dataset;
    DataRecord record1;
    record1.setValue("name", " Alice ");
    record1.setValue("age", "29");
    record1.setValue("salary", "50000");
    record1.setValue("city", "Paris");

    DataRecord record2;
    record2.setValue("name", "Bob");
    record2.setValue("age", "35");
    record2.setValue("salary", "62000");
    record2.setValue("city", "London");

    dataset.addRecord(record1);
    dataset.addRecord(record2);

    Cleaner cleaner;
    cleaner.process(dataset);

    assert(dataset.records().at(0).getValue("name") == "Alice");

    Normalizer normalizer;
    normalizer.process(dataset);
    assert(dataset.records().at(0).getValue("city") == "paris");

    Aggregator aggregator;
    assert(aggregator.totalRecords(dataset) == 2);
    assert(aggregator.averageSalary(dataset) > 0.0);

    return 0;
}
