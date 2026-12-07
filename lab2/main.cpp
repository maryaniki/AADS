import std;

template <typename T>
struct Node
{
    T data;
    Node<T>* next;
    Node<T>* prev;
    Node(const T& value): data(value), next(nullptr), prev(nullptr){}
};

template <typename T>
class LinkedList
{
private:
    Node<T>* head;
    Node<T>* tail;

    void clear()
    {
        if (head == nullptr)
        {
            return;
        }
        Node<T>* current = head->next;
        while (current != head)
        {
            Node<T>* next_node = current->next;

            delete current;

            current = next_node;
        }
        delete head;
        head = nullptr;
        tail = nullptr;
    }

public:
    LinkedList(): head(nullptr), tail(nullptr){}

    bool empty() const
    {
        return head == nullptr;
    }

    LinkedList(LinkedList& other): head(nullptr), tail(nullptr)
    {
        if (other.empty())
        {
            return;
        }
        Node<T>* current = other.head;
        do
        {
            Node<T>* new_node = new Node<T>(current->data);

            if (empty())
            {
                head = new_node;
                tail = new_node;

                head->next = head;
                head->prev = head;
            }
            else
            {
                new_node->prev = tail;
                new_node->next = head;

                tail->next = new_node;
                head->prev = new_node;

                tail = new_node;
            }

            current = current->next;

        } while (current != other.head);
    }


    LinkedList(size_t count, T min_value, T max_value, int seed): head(nullptr), tail(nullptr)
    {
        static_assert(std::is_integral_v<T>, "An integer type is required.");

        if (min_value >= max_value)
        {
            throw std::invalid_argument("Min is greater than max");
        }

        std::mt19937 generator(seed);
        std::uniform_int_distribution<T> distribution(min_value, max_value);

        for (size_t i = 0; i < count; ++i)
        {
            T value = distribution(generator);
            Node<T>* new_node = new Node<T>(value);

            if (empty())
            {
                head = new_node;
                tail = new_node;

                head->next = head;
                head->prev = head;
            }
            else
            {
                new_node->prev = tail;
                new_node->next = head;

                tail->next = new_node;
                head->prev = new_node;

                tail = new_node;
            }
        }
    }

    ~LinkedList() {
        clear();
    }

    friend std::ostream& operator<<(std::ostream& out, const LinkedList<T>& list)
    {
        if (list.empty())
        {
            out << "List is empty";
            return out;
        }

        const Node<T>* current = list.head;

        do
        {
            out << current->data;
            current = current->next;
            if (current != list.head)
            {
                out << " -> ";
            }

        } while (current != list.head);

        out << " -> ...";
        return out;
    }

    LinkedList& operator=(const LinkedList& other)
    {
        if (this == &other)
        {
            return *this;
        }

        clear();

        if (other.empty())
        {
            return *this;
        }

        const Node<T>* current = other.head;

        do
        {
            Node<T>* new_node = new Node<T>(current->data);

            if (empty())
            {
                head = new_node;
                tail = new_node;

                head->next = head;
                head->prev = head;
            }
            else
            {
                new_node->prev = tail;
                new_node->next = head;

                tail->next = new_node;
                head->prev = new_node;

                tail = new_node;
            }

            current = current->next;

        } while (current != other.head);

        return *this;
    }


    void push_tail(const T& value)
    {
        Node<T>* new_node = new Node<T>(value);

        if (empty())
        {
            head = new_node;
            tail = new_node;

            head->next = head;
            head->prev = head;
        }
        else
        {
            new_node->next = head;
            new_node->prev = tail;
  
            tail->next = new_node;
            head->prev = new_node;

            tail = new_node;
        }
    }

    void push_tail(const LinkedList& other)
    {
        if (this == &other)
        {
            throw std::invalid_argument("Cannot add an element to the end of itself");
        }

        if (other.empty())
        {
            return;
        }

        const Node<T>* current = other.head;
        do
        {
            push_tail(current->data);

            current = current->next;

        } while (current != other.head);
    }

};



int main()
{
    LinkedList<int> list1;
    std::cout << "Default constructor:\n";
    std::cout << "List is empty: " << list1.empty() << '\n';

    LinkedList<int> list2(list1);
    std::cout << "\nCopy constructor:\n";
    std::cout << "Copy is empty: " << list2.empty() << '\n';

    LinkedList<int> list3(5, 1, 50, 67);
    std::cout << "\nRandom constructor:" << list3 << '\n';

    list1 = list3;
    std::cout << "\nList 1 after = : " << list1 << '\n';
    list1 = list1;
    std::cout << list1 << '\n';

    list2.push_tail(10);
    list2.push_tail(20);
    list2.push_tail(30);
    std::cout << "\nList2 push_tail: " << list2 << '\n';

    list1.push_tail(list2);
    std::cout << "\nList1 after push_tail list2: " << list1 << '\n';

    return 0;
}
