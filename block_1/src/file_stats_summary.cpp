#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

static const std::vector<std::string> fields{"Count", "Sum", "Min", "Max", "Mean"};
static const std::string log_path{"/tmp/stats_history.log"};

std::vector<std::string> get_path() {
    std::vector<std::string> paths{};
    std::string path{};

    while (std::getline(std::cin >> std::ws, path)) {
        paths.push_back(path);
    }

    return paths;
}

std::vector<std::int64_t> process_file(std::string path) {
    std::ifstream fin{path};
    std::vector<int64_t> stats{};

    if (!static_cast<bool>(fin)) {
        std::cerr << "The file could not be opened" << '\n';
        return stats;
    }

    std::int64_t num{}, min{std::numeric_limits<std::int64_t>::max()},
            max{std::numeric_limits<std::int64_t>::lowest()}, count{}, sum{};

    while (fin >> num) {
        if (num < min) {
            min = num;
        }

        if (max < num) {
            max = num;
        }

        count += 1;
        sum += num;
    }

    if (!fin.eof()) {
        std::cerr << "The data in the input file is invalid" << '\n';
        return stats;
    }

    stats.push_back(count);
    stats.push_back(sum);
    stats.push_back(min);
    stats.push_back(max);

    return stats;
}

void write_output(std::string path, std::vector<std::int64_t> stats) {
    std::ofstream fout;
    fout.open(path, std::ios::trunc);

    if (!static_cast<bool>(fout)) {
        std::cerr << "The output file could not be opened" << '\n';
        return;
    }

    if (stats[0] == 0) {
        std::string no_elements;
        no_elements = "Count: 0\nSum: 0\nMin: N/A\nMax: N/A\nMean: N/A\n";
        fout << no_elements;
        return;
    }

    for (std::size_t i = 0; i < stats.size(); i++) {
        fout << fields[i] << ": " << stats[i] << '\n';
    }

    long double mean{static_cast<double>(stats[1]) / static_cast<double>(stats[0])};
    fout << "Mean: " << mean << '\n';

    return;
}

bool update_logs(std::string in_path, std::int64_t count, std::int64_t sum) {
    std::ofstream logs;
    logs.open(log_path, std::ios::app);

    if (!static_cast<bool>(logs)) {
        return false;
    }

    logs << "<" << in_path << ">: ";
    logs << "count=" << count;
    logs << "sum=" << sum << '\n';

    return true;
}

int main() {
    std::vector<std::string> paths{get_path()};

    if (paths.size() < 2) {
        std::cerr << "two file, input and output are required";
        return 1;
    }
    std::vector<int64_t> stats{process_file(paths[0])};

    if (stats.empty()) {
        return 1;
    }

    write_output(paths[1], stats);
    if (!update_logs(paths[0], stats[0], stats[1])) {
        std::cerr << "Could not update the logs";
    }

    return 0;
}

/*
block_1/src/file_stats_summary.cpp:64:30: warning: narrowing conversion of
‘(
    (
        (
        stats.std::vector<long int>::operator[](0),
            (
            stats.std::vector<long int>::operator[](1),
                (
                    (stats.operator[](size_type)(0)) == 0
                    ||
                    (stats.operator[](size_type)(1)) == -9223372036854775808
                    &&
                    (stats.operator[](size_type)(0)) == -1
                )
            )
        )
        ?
        <ubsan routine call> : (void)0
    ),
    (
    stats.std::vector<long int>::operator[](1) / stats.std::vector<long
int>::operator[](0)
    )
)’
from ‘__gnu_cxx::__alloc_traits<
    std::allocator<long int>,
    long int
>::value_type’ {aka ‘long int’} to ‘double’ [-Wnarrowing]
   64 |         double mean{stats[1] / stats[0]};
*/