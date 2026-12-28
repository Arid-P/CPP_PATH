#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::ptrdiff_t linear_search(std::vector<double> arr, double target) {
    for (std::size_t i = 0; i < arr.size(); i++) {
        if (arr[i] == target) {
            return i;
        }
    }

    return -1;
}

std::vector<double> compute_min_max_mean(std::vector<double> arr) {
    std::vector<double> result{};

    if (arr.size() == 1) {
        for (int i = 0; i < 3; i++) {
            result.push_back(arr[0]);
        }
    } else if (arr.size() > 1) {
        // min and max substitutes
        result.push_back(0);
        result.push_back(0);

        long double sum{};
        bool min{true}, max{true};

        for (auto el : arr) {
            if (min || result[0] > el) {
                result[0] = el;
                min = false;
            }

            if (max || result[1] < el) {
                result[1] = el;
                max = false;
            }

            sum += el;
        }

        result.push_back(
                static_cast<double>(sum / static_cast<long double>(arr.size()))
        ); // mean
        // alternatively: mean += (el - mean) / k; also works
    }

    return result;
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
    std::cout << "Enter numbers separated by spaces: ";
    std::vector<double> arr = input_arr();
    std::vector<double> result = compute_min_max_mean(arr);

    if (arr.empty()) {
        std::cout << "List is empty!" << '\n';
        return 0;
    }

    std::cout << "\n--- Statistics ---" << '\n';
    std::cout << "Minimum: " << result[0] << '\n';
    std::cout << "Maximum: " << result[1] << '\n';
    std::cout << "Mean:    " << result[2] << '\n';

    double target;
    std::cout << "\nEnter a number to search for: ";
    std::cin >> target;
    std::ptrdiff_t index = linear_search(arr, target);

    if (index == -1) {
        std::cout << "Number " << target << " was not found in the list." << '\n';
    } else {
        std::cout << "Number " << target << " found at index " << index << "." << '\n';
    }

    return 0;
}