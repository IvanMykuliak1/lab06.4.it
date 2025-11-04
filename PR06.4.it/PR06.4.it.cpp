#include <iostream>
#include <random>
#include <iomanip>
#include <cmath>
#include <algorithm> 


//зап. дин масив ранд числами
void fillArray(double* array, size_t array_size, std::mt19937& gen) {
    std::uniform_real_distribution<double> distribution(-50.0, 50.0);
    for (size_t i = 0; i < array_size; i++) {
        array[i] = distribution(gen);
    }
}

//виводить мас
void printArray(double* array, size_t array_size) {
    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < array_size; i++) {
        std::cout << array[i] << "  ";
    }
    std::cout << std::endl;
}



//oбч. кількість елементів масиву, менших за C зд 1
int count_less_than_C(const double* array, size_t array_size, double C) { 
    int count = 0;
    for (size_t i = 0; i < array_size; i++) {
        if (array[i] < C) {
            count++;
        }
    }
    return count;
}


// Знаходить індекс останнього від'ємного елемента у масиві або -1, якщо від'ємних немa 
int find_last_negative_index(const double* array, size_t array_size) {
    for (int i = (int)array_size - 1; i >= 0; i--) {
        if (array[i] < 0.0) {
            return i;
        }
    }
    return -1;
}

//oбч. суму елементів масиву, розташ. після останнього від'ємного елемента з 1.2
double sum_after_last_negative(const double* array, size_t array_size) { 
    int last_neg_index = find_last_negative_index(array, array_size);
    double sum = 0.0;

    //якшовід'ємний елемент знайдено і це не останній елемент масиву
    if (last_neg_index != -1 && (size_t)last_neg_index < array_size - 1) {
        for (size_t i = last_neg_index + 1; i < array_size; i++) {
            sum += array[i];
        }
    }
    return sum;
}

//знах. максимальний елемент у масиві
double find_max_element(const double* array, size_t array_size) {
    if (array_size == 0) return 0.0; // Або кинути виключення
    double max_val = array[0];
    for (size_t i = 1; i < array_size; i++) {
        if (array[i] > max_val) {
            max_val = array[i];
        }
    }
    return max_val;
}


//Переставляє елементи масиву: спочатку ті, що відрізняються від максимального не більше ніж на 20%, потім інші зд 2
void rearrange_array(double* array, size_t array_size) { 
    if (array_size <= 1)
        return;

    double max_val = find_max_element(array, array_size);

    if (max_val == 0.0)
        return; 

    //поріг
    double threshold = 0.2 * std::abs(max_val);

    int current_pos = 0;

    //перший прох
    for (size_t i = 0; i < array_size; i++) {
        if (std::abs(array[i] - max_val) <= threshold) {

            std::swap(array[i], array[current_pos]);
            current_pos++;
        }
    }
}

int main() {

    std::cout.tie(NULL);

    std::random_device random_device;
    std::mt19937 gen(random_device());

    size_t n;
    double C; 

    std::cout << "Enter array size (n): ";
    if (!(std::cin >> n) || n == 0) {
        std::cerr << "Error entering n." << std::endl;
        return 1;
    }

    std::cout << "Enter C : ";
    if (!(std::cin >> C)) {
        std::cerr << "Еrror entering C." << std::endl;
        return 1;
    }

    // Створення динамічного масиву
    double* array = new double[n];

    {
        fillArray(array, n, gen);

        std::cout << "\n--- Starts array ---" << std::endl;
        printArray(array, n);
    }


    std::cout << "\n--- Results (Task 1) ---" << std::endl;

    //з1.1
    {
        int count = count_less_than_C(array, n, C);
        std::cout << "1.1. number of elements less than " << C << ": " << count << std::endl;
    }

    //з1.2
    {
        double sum = sum_after_last_negative(array, n);
        std::cout << "1.2. sum parts of elements after last negative: " << sum << std::endl;
    }

    //з2
    {
        rearrange_array(array, n);

        std::cout << "\n--- Modificated masssive (Task 2) ---" << std::endl;
        printArray(array, n);
    }

    //зв пам
    delete[] array;

    return 0;
}