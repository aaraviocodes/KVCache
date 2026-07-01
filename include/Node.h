#pragma once

template<typename K, typename V>
struct Node
{
    K key;
    V value;

    Node* prev;
    Node* next;

    Node(const K& k, const V& v)
        : key(k),
          value(v),
          prev(nullptr),
          next(nullptr)
    {}
};