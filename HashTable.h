#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../../PRA_2627_P1/Practica_1/Parte_1/ListLinked.h"

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;

        int h(std::string key) {
            int sum = 0;
            for (size_t i = 0; i < key.size(); i++) {
                sum += int(key.at(i));
            }
            return sum % max;
        }

    public:
        HashTable(int size) {
            table = new ListLinked<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

        ~HashTable() {
            delete[] table;
        }

        int capacity() {
            return max;
        }

        int entries() override {
            return n;
        }

        void insert(std::string key, V value) override {
            int pos = h(key);
            if (table[pos].search(TableEntry<V>(key)) != -1) {
                throw std::runtime_error("Key '" + key + "' already exists!");
            }
            table[pos].prepend(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int pos = h(key);
            int idx = table[pos].search(TableEntry<V>(key));
            if (idx == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            return table[pos].get(idx).value;
        }

        V remove(std::string key) override {
            int pos = h(key);
            int idx = table[pos].search(TableEntry<V>(key));
            if (idx == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            V val = table[pos].remove(idx).value;
            n--;
            return val;
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
            out << "==============\n\n";
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==\n\n";
                out << th.table[i] << "\n\n";
            }
            out << "==============\n";
            return out;
        }
};

#endif
