#include <iostream>
#include <fstream>
#include <string>
#include <stdlib.h>
#include <vector>

#define INPUTFILE "inlet.in"
#define OUTPUTFILE "outlet.in"

struct ListNode { // ListNode модифицировать нельзя
    ListNode *prev = nullptr; // указатель на предыдущий элемент или nullptr
    ListNode *next = nullptr; // указатель на следующий элемент или nullptr
    ListNode *rand = nullptr; // указатель на произвольный элемент данного списка, либо 'nullptr'
    std::string data; // произвольные пользовательские данные
};

class List
{
private:
    ListNode *head_list;
    ListNode *iter_node;
    size_t size;
public:
    List()
    {
        head_list = new ListNode();
        iter_node = nullptr;
        size = 0;
    }
    ~List()
    {
        iter_node = head_list;
        ListNode *next_node;
        while (iter_node->next != nullptr)
        {
            next_node = iter_node;
            iter_node = iter_node->next;
            delete next_node;
            next_node = nullptr;
        }
        delete iter_node;
        iter_node = nullptr;
    }

    ListNode *Add(std::string data)
    {
        if (size == 0)
        {
            head_list->rand = head_list;
            head_list->next = nullptr;
            head_list->prev = nullptr;
            head_list->data = std::string(data);
            size++;
            return head_list;
        }
        iter_node = head_list;
        while (iter_node->next != nullptr)
        {
            iter_node = iter_node->next;
        }
        iter_node->next = new ListNode();
        iter_node->next->data = data;
        iter_node->next->prev = iter_node;
        iter_node->next->next = nullptr;
        iter_node->next->rand = iter_node->next->rand;
        size++;
        return iter_node->next;
    }

    ListNode *GetElement(size_t iter)
    {
        if (iter > size) return nullptr;
        iter_node = head_list;
        if (iter == 0) return iter_node;
        for (int i = 0; i < iter; i++)
            iter_node = iter_node->next;
        return iter_node;
    }

    void SetRands(std::vector<int> &indexes)
    {
        if (size != indexes.size()) throw std::string("Error! Size mismatch!");
        for (size_t i = 0; i < indexes.size(); i++)
        {
            if (indexes[i] <= -1)
            {
                GetElement(i)->rand = nullptr;
            }
            else
            {
                GetElement(i)->rand = GetElement(indexes[i] - 1);
            }
        }
    }

    void printRandNodes()
    {
        iter_node = head_list;
        while (iter_node->next != nullptr)
        {
            if (iter_node->rand != nullptr)
                std::cout << iter_node->data << "\t" << iter_node->rand->data << std::endl;
            else
                std::cout << iter_node->data << "\tnullptr\n";
            iter_node = iter_node->next;
        }
        if (iter_node->rand != nullptr)
            std::cout << iter_node->data << "\t" << iter_node->rand->data << std::endl;
        else
            std::cout << iter_node->data << "\tnullptr\n";
    }

    int GetIndex(ListNode *node)
    {
        if (node == nullptr) return -1;
        size_t index = 0;
        iter_node = head_list;
        while (iter_node->next != nullptr)
        {
            if (iter_node == node)
                return index;
            iter_node = iter_node->next;
            index++;
        }
        return iter_node == node ? index : 0;
    }

    size_t GetSize() { return size; }
};

int main()
{
    List list;
    
    std::ifstream file_in(INPUTFILE);
    if (!file_in.is_open())
    {
        std::cerr << "ERROR WHEN OPENNING INPUT FILE\n";
        return -1;
    }
    std::string info;
    std::string data;
    int n = 0;
    int j = 0;
    std::string number;
    std::vector<int>indexes{};
    while (!file_in.eof())
    {
        data = "";
        number = "";
        getline(file_in, info);
        for (int i = 0; info[i] != ';'; i++)
        {
            data += info[i];
            j = i;
        }
        for (int i = j+2; i < info.length(); i++)
        {
            number += info[i];
        }
        n = atoi(number.c_str());
        indexes.push_back(n);
        list.Add(data);
    }
    file_in.close();
    try
    {
        list.SetRands(indexes);
    }
    catch (std::string msg)
    {
        std::cerr << msg;
    }
    std::cout << "Print rand nodes\n";
    list.printRandNodes();

    for (size_t i = 0; i < list.GetSize(); i++)
    {
        std::cout << i << "\t" <<list.GetElement(i)->data << "\t" << list.GetIndex(list.GetElement(i)->rand) << std::endl;
    }
    std::ofstream outfile(OUTPUTFILE);
    if (!outfile.is_open())
    {
        std::cerr << "ERROR WHEN OPENNING OUTPUT FILE\n";
        return -2;
    }
    ListNode *node;
    int randindex, previndex, nextindex;
    for (int i = 0; i < list.GetSize(); i++)
    {
        node = list.GetElement(i);
        randindex = list.GetIndex(node->rand) == -1 ? -1 : list.GetIndex(node->rand) + 1;
        previndex = list.GetIndex(node->prev) == -1 ? -1 : list.GetIndex(node->prev) + 1;
        nextindex = list.GetIndex(node->next) == -1 ? -1 : list.GetIndex(node->next) + 1;
        outfile << node->data << ";" << randindex << ";" << previndex << ";" << nextindex << "\n";
    }
    outfile.close();
    return 0;
}