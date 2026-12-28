#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::vector<double> second_largest(std::vector<double> arr) {
    std::vector<double> result{};

    if (arr.size() < 1) {
        return result;
    } else if (arr.size() == 1) {
        result.push_back(arr[0]);
        return result;
    } else if (arr.size() == 2) {
        if (arr[0] == arr[1]) {
            result.push_back(arr[0]);
        } else if (arr[0] > arr[1]) {
            result.push_back(arr[0]);
            result.push_back(arr[1]);
        } else {
            result.push_back(arr[1]);
            result.push_back(arr[0]);
        }

        return result;
    } else {
        bool all_el_same{true};

        for (std::size_t i = 0; i < arr.size() - 1; i++) {
            if (arr[i] != arr[i + 1]) {
                all_el_same = false;
            }
        }

        if (all_el_same) {
            result.push_back(arr[0]);
            return result;
        }
    }

    double max{}, smax{}; // upper, lower
    bool max_from_arr{false}, smax_from_arr{false};

    for (auto el : arr) {
        if (!max_from_arr || max < el) {
            if (max_from_arr) {
                smax = max;
                smax_from_arr = true;
            }

            max = el;
            max_from_arr = true;
        } else if (el != max && (!smax_from_arr || smax < el)) {
            smax = el;
            smax_from_arr = true;
        }
    }

    result.push_back(max);
    result.push_back(smax);

    return result;
}

void test() {
    std::vector<std::vector<double>> result{
            second_largest({12.5, 45.2, 2.1, 45.2, 31.4, 8.7}),
            second_largest({5, 10, 2}), second_largest({10, 10, 10})
    };

    for (auto arr : result) {
        for (auto el : arr) {
            std::cout << el << ", ";
        }
    }
    std::cout << '\n' << "done";
    return;
}

void personal(std::vector<double> arr) {
    auto res{second_largest(arr)};

    for (auto el : res) {
        std::cout << el << ", ";
    }
    std::cout << "\ndone\n";
}

std::vector<double> input_arr() {
    std::string line{};
    getline(std::cin >> std::ws, line);
    std::istringstream numstream{line};

    std::vector<double> arr{};
    double el{};

    while (numstream >> el) {
        arr.push_back(el);
    }

    return arr;
}

int main() {
    std::cout << "--- Program 14: Largest and Second Largest in List ---" << '\n';

    std::cout << "Enter numbers separated by spaces: " << '\n';
    auto arr = input_arr();
    auto result = second_largest(arr);

    // print(f"\nGiven list: {numbers}")
    // print(f"Largest:        {first}")
    // print(f"Second Largest: {second}")

    std::cout << "Given list: [";
    for (std::size_t i=0; i < arr.size(); i++) {
        if (i != arr.size() - 1) {
            std::cout << arr[i] << ", ";
        } else {
            std::cout << arr[i];
        }
    }
    std::cout << "]" << '\n';

    std::string first{"None"}, second{"None"};

    if (result.empty()) {
    } else if (result.size() == 1) {
        std::ostringstream oss{};
        oss << result[0];
        first = oss.str();
    } else {
        std::ostringstream oss{};
        oss << result[0];
        first = oss.str();

        oss.str("");
        oss.clear();

        oss << result[1];
        second = oss.str();
    }

    std::cout << "Largest:        " << first << '\n';
    std::cout << "Second Largest: " << second << '\n';

    return 0;
}