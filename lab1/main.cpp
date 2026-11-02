import std;

template <typename T>
class Set
{
private:
    T* data;
    size_t size;
    size_t capacity;

    void add(const T& value)
    {
        if (contains(value))
        {
            return;
        }
        if (size == capacity)
        {
            size_t newCapacity = (capacity == 0) ? 2 : capacity * 2;
            resize(newCapacity);
        }
        data[size] = value;
        ++size;
    }

    void resize(size_t newCapacity) 
    {
        T* newData = new T[newCapacity];

        for (size_t i = 0; i < size; ++i)
        {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

    bool equal(const T& first, const T& second) const
    {
        double eps = 1e-6;
        if constexpr (std::is_floating_point_v<T>)
        {
            return std::abs(first - second) < eps;
        }
        else if constexpr (std::is_same_v<T, std::pair<int, double>>)
        {
            return first.first == second.first && std::abs(first.second - second.second) < eps;
        }
        else
        {
            return first == second;
        }
    }

    void remove(const T& value) //можно сделать через swap, чтобы сложность не была О^2
    {
        for (size_t i = 0; i < size; ++i)
        {
            if (equal(data[i], value))
            {
                for (size_t j = i; j + 1 < size; ++j)
                {
                    data[j] = data[j + 1];
                }
                --size;
                return;
            }
        }
    }

public:
    Set() : data(nullptr), size(0), capacity(0) {}

    template <size_t N>
    Set(const T(&arr)[N])
    {
        if (N == 0) 
        {
            return;
        }
        capacity = N;
        size = 0;
        data = new T[capacity];
        for (size_t i = 0; i < N; ++i)
        {
            add(arr[i]);
        }
    }

    Set(size_t count, const T& min, const T& max): data(nullptr), size(0), capacity(0)
    {
        if (min > max)
        {
            throw std::invalid_argument("min is greater than max");
        }

        std::random_device r;
        std::default_random_engine generator(r());

        if constexpr (std::is_integral_v<T>) //for в if, а не наоборот, иначе мы каждый раз проверяем на тип данных
        {
            for (size_t i = 0; i < count; ++i)
            {
                std::uniform_int_distribution<T> distribution(min, max);
                add(distribution(generator));
            }
        }

        else if constexpr (std::is_floating_point_v<T>)
        {
            for (size_t i = 0; i < count; ++i)
            {
                std::uniform_real_distribution<T> distribution(min, max);
                add(distribution(generator));
            }
        }
    }

    Set(size_t count, size_t min, size_t max): data(nullptr), size(0), capacity(0)
    {
        if ((min > max) || (min == max))
        {
            throw std::invalid_argument("min is greater than max");
        }

        std::random_device r;
        std::default_random_engine generator(r());
        std::uniform_int_distribution<size_t> lengthDistribution(min, max);
        std::uniform_int_distribution<int> characterDistribution(0, 25);
        for (size_t i = 0; i < count; ++i)
        {
            size_t length = lengthDistribution(generator);
            std::string value;
            for (size_t j = 0; j < length; ++j)
            {
                char character = static_cast<char>('a' + characterDistribution(generator));
                value += character;
            }
            add(value);
        }
    }

    Set(size_t count, const std::pair<int,int>& value_int, const std::pair<double, double>& value_double): data(nullptr), size(0), capacity(0)
    {
        if ((value_int.first > value_int.second) || (value_int.first == value_int.second) || (value_double.first > value_double.second) || (value_double.first == value_double.second))
        {
            throw std::invalid_argument("min is greater than max");
        }
        std::random_device r;
        std::default_random_engine generator(r());
        std::uniform_int_distribution<int> intDistribution(value_int.first,value_int.second);
        std::uniform_real_distribution<double> doubleDistribution(value_double.first, value_double.second);

        for (size_t i = 0; i < count; ++i)
        {
            int first = intDistribution(generator);
            double second = doubleDistribution(generator);
            add({first, second});
        }
    }

    Set(const Set& other) : data(nullptr), size(other.size), capacity(other.capacity)
    {
        if (capacity > 0)
        {
            data = new T[capacity];
            for (size_t i = 0; i < size; ++i)
            {
                data[i] = other.data[i];
            }
        }
    }


    ~Set()
    {
        delete[] data;
    }

    size_t getSize() const
    {
        return size;
    }

    bool contains(const T& value) const
    {
        if (size == 0)
        {
            return false;
        }

        for (size_t i = 0; i < size; ++i)
        {
            if (equal(data[i], value))
            {
                return true;
            }
        }

        return false;
    }

    bool operator==(const Set& other) const
    {
        if (size != other.size)
        {
            return false;
        }
        for (size_t i = 0; i < size; ++i)
        {
            if (!other.contains(data[i]))
            {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const Set& other) const
    {
        return !(*this == other);
    }

    T& operator [](size_t index) 
    {
        if (index >= size)
        {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    const T& operator[](size_t index) const
    {
        if (index >= size)
        {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    Set& operator=(const Set& other)
    {
        if (this == &other)
        {
            return *this;
        }

        delete[] data;

        size = other.size;
        capacity = other.capacity;

        if (capacity > 0)
        {
            data = new T[capacity];

            for (size_t i = 0; i < size; ++i)
            {
                data[i] = other.data[i];
            }
        }
        else
        {
            data = nullptr;
        }

        return *this;
    }


    Set operator+(const Set& other) const
    {
        Set result(*this);
        for (size_t i = 0; i < other.size; ++i)
        {
            result.add(other.data[i]);
        }

        return result;
    }

    Set operator-(const Set& other) const
    {
        Set result(*this);

        for (size_t i = 0; i < other.size; ++i)
        {
            result.remove(other.data[i]);
        }

        return result;
    }

    Set operator+(const T& value) const
    {
        Set result(*this);
        result.add(value);
        return result;
    }

    Set& operator+=(const T& value)
    {
        add(value);
        return *this;
    }

    Set operator-(const T& value) const
    {
        Set result(*this);
        result.remove(value);
        return result;
    }

    Set& operator-=(const T& value)
    {
        remove(value);
        return *this;
    }

    Set intersection(const Set& other)
    {
        Set result;
        for (size_t i = 0; i < size; ++i) {
            if (other.contains(data[i]))
            {
                result.add(data[i]);
            }
        }
        return result;
    }
};

template <typename T>
std::ostream& operator<<(std::ostream& out, const Set<T>& set)
{
    out << "{";
    for (size_t i = 0; i < set.getSize(); ++i)
    {
        if (i > 0)
        {
            out << ", ";
        }

        if constexpr (std::is_same_v<T, std::pair<int, double>>)
        {
            out << '(' << set[i].first << ", " << set[i].second << ')';
        }
        else
        {
            out << set[i];
        }
    }
    out << "}";
    return out;
}

template <typename T>
Set<T> only(Set<T> first, Set<T> second) {
    Set<T> common = first.intersection(second);
    for (size_t i = 0; i < common.getSize(); ++i)
    {
        first -= common[i];
        second -= common[i];
    }
    return first + second;
}

int main() {
    std::cout << "INT\n";
    Set<int> numbers;
    numbers = numbers + 10 + 20 + 30 + 20;
    std::cout << "Set: " << numbers << '\n';

    int values_int[] = { 1, 2, 3, 2, 4 };
    Set<int> test_int(values_int);
    test_int += 4;
    test_int += 5;
    test_int += 6;
    std::cout << "Other set: " << test_int << '\n';
    test_int -= 4;
    test_int = test_int - 5;
    std::cout << "Other set after minus: " << test_int << '\n';

    Set<int> rand_numbers(5, 1, 100);
    std::cout << "Random int: " << rand_numbers << '\n';

    int arr1[] = { 1,2,3 };
    Set<int> first(arr1);
    int arr2[] = { 3,4,5 };
    Set<int> second(arr2);
    Set<int> plusSet = first + second;
    Set<int> minusSet = first - second;
    std::cout << "A: " << first << '\n';
    std::cout << "B: " << second << '\n';
    std::cout << "A + B: " << plusSet << '\n';
    std::cout << "A - B: " << minusSet << '\n';

    Set<int> result = first.intersection(second);
    std::cout << "A intersects with B: " << result << '\n';

    Set<int> res = only(first, second);
    std::cout << "Task1, elements are only in 1 set" << res << '\n';




    std::cout << "\nFLOAT\n";
    Set<float> floats;
    floats = floats + 10.5f + 20.25f + 20.25f;
    std::cout << "Set: " << floats << '\n';

    float values_float[] = { 1.5f, 2.5f, 3.5f, 2.5f, 4.5f };
    Set<float> test_float(values_float);
    test_float+= 4.5f;
    test_float+= 5.5f;
    test_float+= 6.5f;
    std::cout << "Other set: " << test_float << '\n';

    Set<float> rand_floats(5, 1.0f, 50.0f);
    std::cout << "Random floats: " << rand_floats << '\n';
 



    std::cout << "\nSTRING\n";
    Set<std::string> words;
    words = words + "apple" + "banana" + "banana";
    std::cout << "Set: " << words << '\n';

    std::string values_string[] = { "cat", "dog", "cat"};
    Set<std::string> test_string(values_string);
    test_string += "pig";
    test_string += "cow";
    std::cout << "Other set: " << test_string << '\n';

    Set<std::string> rand_words(5, 1, 6);
    std::cout << "Random string: " << rand_words << '\n';




    std::cout << "\nPAIR\n";
    Set<std::pair<int, double>> pairs;
    pairs = pairs + std::pair<int, double>{1, 2.3} + std::pair<int, double>{2, 4.5} + std::pair<int, double>{1, 2.3};
    std::cout << "Set: " << pairs << '\n';

    std::pair<int,double> values_pairs[] =
    {
        {5, 2.8},
        {6, 7.6},
        {7, 1.8},
        {6, 7.6}
    };
    Set<std::pair<int, double>> test_pairs(values_pairs);
    std::cout << "Other set: " << test_pairs << '\n';

    Set<std::pair<int, double>> rand_pairs(5, std::pair<int, int>{1, 10}, std::pair<double, double>{1.0,10.0});
    std::cout << "Random pairs: " << rand_pairs << '\n';

    return 0;
}