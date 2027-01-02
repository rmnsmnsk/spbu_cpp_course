#include "number.hpp"
#include <unordered_map>

//helpful functions

int* resize(int* s, int& capacity) {
    int new_capacity = capacity * 2;
    int* d = new int[new_capacity];

    for (int i = 0; i < capacity; i++){
        d[i] = s[i];
    }

    delete[] s;
    capacity = new_capacity;
    return d;
}

int *copy(int *current, int *to_copy, int size){

    for (int i = 0; i < size; i++){
        current[i] = to_copy[i];
    }

    return current;

}

int calculate_number(int *dividers, int size){
    int result = 1;
    for (int i = 0; i < size; i++){
        result *= dividers[i];
    }
    return result;
}

bool is_sorted(int * dividers, int size){
    for (int i = 0; i < size-1; i++){
        if (dividers[i] > dividers[i + 1]){
            return false;
        }
    }
    return true;
}



//helpful functions

//contructors and desctrcutors

PositiveNumber::PositiveNumber(int value, bool sorted)
    : number(value),
      dividers_(nullptr),
      size(0),
      capacity(10),
      sorted(sorted) {
    dividers_ = new int[capacity];

    for (int i = 2; i * i <= value; i++) {
        if (value % i == 0){
            while (value % i == 0){
                if (size >= capacity){
                    dividers_ = resize(dividers_, capacity);
                }
                dividers_[size] = i;
                size++;
                value /= i;
            }
        }
    }

    if (value != 1){
        if (size >= capacity){
            dividers_ = resize(dividers_, capacity);
        }
        dividers_[size++] = value;
    }

}

PositiveNumber::PositiveNumber(const PositiveNumber& other){
    number = other.number;
    size = other.size;
    capacity = other.capacity;
    sorted = other.sorted;
    int *dividers = new int[capacity];
    dividers = copy(dividers, other.dividers_, other.size);
    dividers_ = dividers;


}

PositiveNumber& PositiveNumber::operator=(const PositiveNumber& other){

    if (this == &other){
        return *this;
    }

    delete[] dividers_;

    number = other.number;
    size = other.size;
    capacity = other.capacity;
    sorted = other.sorted;
    int *dividers = new int[capacity];
    dividers = copy(dividers, other.dividers_, other.size);
    dividers_ = dividers;

    return *this;

}

PositiveNumber::~PositiveNumber(){
    delete[] dividers_;
}

//contructors and desctrcutors

bool PositiveNumber::get_flag(){
    return sorted;
}

void PositiveNumber::reinacilization(int value, bool sorted){
    (*this) = PositiveNumber(value, sorted);
}

void PositiveNumber::change(int x, int y){
    if (sorted == true){
        for (int i = 0; i < size; i++){
            if (dividers_[i] == x){
                dividers_[i] = y;
            }
            if (dividers_[i] > x){
                break;
            }
        }
    }
    else{
        for (int i = 0; i < size; i++){
            if (dividers_[i] == x){
                dividers_[i] = y;
            }
         }
    }

    number = calculate_number(dividers_, size);


}

int PositiveNumber::NOK(const PositiveNumber& other){
    int result = 1;

    if (sorted == true && other.sorted == true){
        int i = 0;
        int j = 0;

        while (i < size && j < other.size){
            if (dividers_[i] == other.dividers_[j]){
                result *= dividers_[i];
                ++i;
                ++j;
            }
            else if (dividers_[i] < other.dividers_[j]){
                result *= dividers_[i];
                ++i;
            }
            else{
                result *= other.dividers_[j];
                ++j;
            }
        }

        while (i < size){
            result *= dividers_[i];
            ++i;
        }

        while (j < other.size){
            result *= other.dividers_[j];
            ++j;
        }
    }
    else{
        std::unordered_map<int, int> dividers_1;
        std::unordered_map<int, int> dividers_2;

        for (int i = 0; i < size; ++i){
            ++dividers_1[dividers_[i]];
        }

        for (int i = 0; i < other.size; ++i){
            ++dividers_2[other.dividers_[i]];
        }

        for (const auto& item : dividers_1){
            int prime = item.first;
            int count = item.second;

            auto it = dividers_2.find(prime);
            if (it != dividers_2.end() && it->second > count){
                count = it->second;
            }

            for (int i = 0; i < count; ++i){
                result *= prime;
            }
        }

        for (const auto& item : dividers_2){
            if (dividers_1.find(item.first) == dividers_1.end()){
                for (int i = 0; i < item.second; ++i){
                    result *= item.first;
                }
            }
        }
    }

    return result;
}

//other functions

int PositiveNumber::NOD(const PositiveNumber& other){
    int result = 1;
    if (sorted == true && other.sorted == true){
        int i = 0;
        int j = 0;
        while (i < size && j < other.size){
            if (dividers_[i] == other.dividers_[j]){
                result *= dividers_[i];
                i++;
                j++;
            }
            else if (dividers_[i] < other.dividers_[j]){
                i++;
            }
            else{
                j++;
            }
        }
    }
    else{

        std::unordered_map<int, int> dividers_1;
        std::unordered_map<int, int> dividers_2;

        for (int i = 0; i < size; ++i) {
            ++dividers_1[dividers_[i]];
        }

        for (int i = 0; i < other.size; ++i) {
            ++dividers_2[other.dividers_[i]];
        }

        for (const auto& item : dividers_1) {
            int prime = item.first;
            int count_1 = item.second;

            auto it = dividers_2.find(prime);

            if (it != dividers_2.end()) {
                int count_2 = it->second;
                int count = (count_1 < count_2) ? count_1 : count_2;

                for (int i = 0; i < count; ++i) {
                    result *= prime;
                }
            }
        }
    }
    return result;
}

//other functions
