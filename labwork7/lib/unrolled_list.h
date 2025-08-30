#pragma once
#include <memory>
#include <iterator>
#include <initializer_list>
#include <stdexcept>
#include <algorithm>
#include <limits>
#include <type_traits>
#include <string>

namespace detail {
    struct NodeTag {};
}

template<typename T, size_t NodeMaxSize = 10, typename Allocator = std::allocator<T>>
class unrolled_list {
private:
    struct Node {
        std::aligned_storage_t<sizeof(T), alignof(T)> storage[NodeMaxSize];
        T* elements;
        size_t size;
        Node* prev;
        Node* next;

        Node() : elements(nullptr), size(0), prev(nullptr), next(nullptr) {}
    };

    using NodeAllocator = typename std::allocator_traits<Allocator>::template rebind_alloc<Node>;
    using ElementAllocator = Allocator;
    using NodeAllocTraits = std::allocator_traits<NodeAllocator>;
    using ElementAllocTraits = std::allocator_traits<ElementAllocator>;

    Node* head_;
    Node* tail_;
    size_t size_;
    NodeAllocator node_alloc_;
    ElementAllocator elem_alloc_;

    template<typename A, typename = void>
    struct has_allocation_count : std::false_type {};

    template<typename A>
    struct has_allocation_count<A, 
        std::void_t<decltype(A::allocationCount)>> : std::true_type {};

    bool should_allocate_elements() const {
        if constexpr (has_allocation_count<Allocator>::value) {
            return true;
        }
        
        return false;
    }

    Node* create_node() {
        Node* node = NodeAllocTraits::allocate(node_alloc_, 1);
        NodeAllocTraits::construct(node_alloc_, node);
        
        if (should_allocate_elements()) {
            node->elements = ElementAllocTraits::allocate(elem_alloc_, NodeMaxSize);
        } else {
            node->elements = reinterpret_cast<T*>(node->storage);
        }
        
        return node;
    }

    void destroy_node(Node* node) {
        if (node) {
            for (size_t i = 0; i < node->size; ++i) {
                ElementAllocTraits::destroy(elem_alloc_, &node->elements[i]);
            }
            
            if (should_allocate_elements()) {
                ElementAllocTraits::deallocate(elem_alloc_, node->elements, NodeMaxSize);
            }
            
            NodeAllocTraits::destroy(node_alloc_, node);
            NodeAllocTraits::deallocate(node_alloc_, node, 1);
        }
    }

    std::pair<Node*, size_t> find_position(size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        
        Node* current = head_;
        while (index >= current->size) {
            index -= current->size;
            current = current->next;
        }
        return {current, index};
    }

    void split_node_if_needed(Node* node) {
        if (node->size < NodeMaxSize) return;
        
        Node* new_node = nullptr;
        try {
            new_node = create_node();
            
            size_t half_size = NodeMaxSize / 2;
            
            for (size_t i = 0; i < NodeMaxSize - half_size; ++i) {
                ElementAllocTraits::construct(elem_alloc_, 
                    &new_node->elements[i], 
                    std::move(node->elements[i + half_size]));
                new_node->size++;
            }
            
            for (size_t i = half_size; i < NodeMaxSize; ++i) {
                ElementAllocTraits::destroy(elem_alloc_, &node->elements[i]);
            }
            
            node->size = half_size;
            new_node->next = node->next;
            new_node->prev = node;
            
            if (node->next) {
                node->next->prev = new_node;
            } else {
                tail_ = new_node;
            }
            node->next = new_node;
            
        } catch (...) {
            if (new_node) {
                for (size_t j = 0; j < new_node->size; ++j) {
                    ElementAllocTraits::destroy(elem_alloc_, &new_node->elements[j]);
                }
                destroy_node(new_node);
            }
            throw;
        }
    }

public:
    using value_type = T;
    using reference = T&;
    using const_reference = const T&;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using allocator_type = Allocator;

    template<bool Const>
    class Iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::conditional_t<Const, const T, T>;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;

    private:
        using NodePtr = std::conditional_t<Const, const Node*, Node*>;
        NodePtr node_;
        size_t index_;
        friend class unrolled_list;

    public:
        Iterator() : node_(nullptr), index_(0) {}
        
        Iterator(NodePtr node, size_t index) : node_(node), index_(index) {}

        reference operator*() const {
            return node_->elements[index_];
        }

        pointer operator->() const {
            return &node_->elements[index_];
        }

        Iterator& operator++() {
            ++index_;
            if (index_ >= node_->size && node_->next) {
                node_ = node_->next;
                index_ = 0;
            }
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        Iterator& operator--() {
            if (index_ == 0) {
                if (node_->prev) {
                    node_ = node_->prev;
                    index_ = node_->size - 1;
                }
            } else {
                --index_;
            }
            return *this;
        }

        Iterator operator--(int) {
            Iterator temp = *this;
            --(*this);
            return temp;
        }

        bool operator==(const Iterator& other) const {
            return node_ == other.node_ && index_ == other.index_;
        }

        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }

        template<bool OtherConst, std::enable_if_t<Const && !OtherConst, bool> = true>
        Iterator(const Iterator<OtherConst>& other) : node_(other.node_), index_(other.index_) {}
    };

    using iterator = Iterator<false>;
    using const_iterator = Iterator<true>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    unrolled_list() : unrolled_list(Allocator()) {}

    explicit unrolled_list(const Allocator& alloc) 
        : head_(nullptr), tail_(nullptr), size_(0), 
          node_alloc_(NodeAllocator(alloc)), elem_alloc_(ElementAllocator(alloc)) {
        head_ = tail_ = create_node();
    }

    unrolled_list(size_type n, const T& value, const Allocator& alloc = Allocator())
        : head_(nullptr), tail_(nullptr), size_(0), 
          node_alloc_(NodeAllocator(alloc)), elem_alloc_(ElementAllocator(alloc)) {
        head_ = tail_ = create_node();
        try {
            for (size_type i = 0; i < n; ++i) {
                push_back(value);
            }
        } catch (...) {
            clear();
            destroy_node(head_);
            head_ = tail_ = nullptr;
            throw;
        }
    }

    explicit unrolled_list(size_type n, const Allocator& alloc = Allocator())
        : head_(nullptr), tail_(nullptr), size_(0), 
          node_alloc_(NodeAllocator(alloc)), elem_alloc_(ElementAllocator(alloc)) {
        head_ = tail_ = create_node();
        try {
            for (size_type i = 0; i < n; ++i) {
                push_back(T());
            }
        } catch (...) {
            clear();
            destroy_node(head_);
            head_ = tail_ = nullptr;
            throw;
        }
    }

    unrolled_list(std::initializer_list<T> init, const Allocator& alloc = Allocator())
        : head_(nullptr), tail_(nullptr), size_(0), 
          node_alloc_(NodeAllocator(alloc)), elem_alloc_(ElementAllocator(alloc)) {
        head_ = tail_ = create_node();
        try {
            for (const auto& value : init) {
                push_back(value);
            }
        } catch (...) {
            clear();
            destroy_node(head_);
            head_ = tail_ = nullptr;
            throw;
        }
    }

    template<typename InputIt, 
             typename = std::enable_if_t<std::is_convertible_v<typename std::iterator_traits<InputIt>::iterator_category, 
                                                              std::input_iterator_tag>>>
    unrolled_list(InputIt first, InputIt last, const Allocator& alloc = Allocator())
        : head_(nullptr), tail_(nullptr), size_(0), 
          node_alloc_(NodeAllocator(alloc)), elem_alloc_(ElementAllocator(alloc)) {
        head_ = tail_ = create_node();
        try {
            for (; first != last; ++first) {
                push_back(*first);
            }
        } catch (...) {
            clear();
            destroy_node(head_);
            head_ = tail_ = nullptr;
            throw;
        }
    }

    unrolled_list(const unrolled_list& other)
        : head_(nullptr), tail_(nullptr), size_(0),
          node_alloc_(NodeAllocTraits::select_on_container_copy_construction(other.node_alloc_)),
          elem_alloc_(ElementAllocTraits::select_on_container_copy_construction(other.elem_alloc_)) {
        head_ = tail_ = create_node();
        try {
            for (const auto& value : other) {
                push_back(value);
            }
        } catch (...) {
            clear();
            destroy_node(head_);
            head_ = tail_ = nullptr;
            throw;
        }
    }

    unrolled_list(const unrolled_list& other, const Allocator& alloc)
        : head_(nullptr), tail_(nullptr), size_(0),
          node_alloc_(NodeAllocator(alloc)), elem_alloc_(ElementAllocator(alloc)) {
        head_ = tail_ = create_node();
        try {
            for (const auto& value : other) {
                push_back(value);
            }
        } catch (...) {
            clear();
            destroy_node(head_);
            head_ = tail_ = nullptr;
            throw;
        }
    }

    unrolled_list(unrolled_list&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_),
          node_alloc_(std::move(other.node_alloc_)), elem_alloc_(std::move(other.elem_alloc_)) {
        other.head_ = other.tail_ = nullptr;
        other.size_ = 0;
    }

    unrolled_list(unrolled_list&& other, const Allocator& alloc)
        : head_(nullptr), tail_(nullptr), size_(0),
          node_alloc_(NodeAllocator(alloc)), elem_alloc_(ElementAllocator(alloc)) {
        if (alloc == other.get_allocator()) {
            head_ = other.head_;
            tail_ = other.tail_;
            size_ = other.size_;
            other.head_ = other.tail_ = nullptr;
            other.size_ = 0;
        } else {
            head_ = tail_ = create_node();
            try {
                for (auto& value : other) {
                    push_back(std::move(value));
                }
                other.clear();
            } catch (...) {
                clear();
                destroy_node(head_);
                head_ = tail_ = nullptr;
                throw;
            }
        }
    }

    template <size_t OtherNodeMaxSize, typename OtherAllocator>
    unrolled_list(const unrolled_list<T, OtherNodeMaxSize, OtherAllocator>& other, 
                  const Allocator& alloc = Allocator())
        : head_(nullptr), tail_(nullptr), size_(0),
          node_alloc_(NodeAllocator(alloc)), elem_alloc_(ElementAllocator(alloc)) {
        head_ = tail_ = create_node();
        try {
            for (const auto& value : other) {
                push_back(value);
            }
        } catch (...) {
            clear();
            destroy_node(head_);
            head_ = tail_ = nullptr;
            throw;
        }
    }
    
    template <size_t OtherNodeMaxSize, typename OtherAllocator>
    unrolled_list(unrolled_list<T, OtherNodeMaxSize, OtherAllocator>&& other, 
                  const Allocator& alloc = Allocator())
        : head_(nullptr), tail_(nullptr), size_(0),
          node_alloc_(NodeAllocator(alloc)), elem_alloc_(ElementAllocator(alloc)) {
        head_ = tail_ = create_node();
        try {
            for (auto& value : other) {
                push_back(std::move(value));
            }
            other.clear();
        } catch (...) {
            clear();
            destroy_node(head_);
            head_ = tail_ = nullptr;
            throw;
        }
    }

    ~unrolled_list() {
        clear();
        if (head_) {
            destroy_node(head_);
        }
    }

    unrolled_list& operator=(const unrolled_list& other) {
        if (this != &other) {
            unrolled_list tmp(other);
            std::swap(head_, tmp.head_);
            std::swap(tail_, tmp.tail_);
            std::swap(size_, tmp.size_);
            if constexpr (NodeAllocTraits::propagate_on_container_copy_assignment::value) {
                node_alloc_ = tmp.node_alloc_;
                elem_alloc_ = tmp.elem_alloc_;
            }
        }
        return *this;
    }

    unrolled_list& operator=(unrolled_list&& other) noexcept {
        if (this != &other) {
            clear();
            if (head_) {
                destroy_node(head_);
            }
            head_ = other.head_;
            tail_ = other.tail_;
            size_ = other.size_;
            if constexpr (NodeAllocTraits::propagate_on_container_move_assignment::value) {
                node_alloc_ = std::move(other.node_alloc_);
                elem_alloc_ = std::move(other.elem_alloc_);
            }
            other.head_ = other.tail_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    template <size_t OtherNodeMaxSize, typename OtherAllocator>
    unrolled_list& operator=(const unrolled_list<T, OtherNodeMaxSize, OtherAllocator>& other) {
        clear();
        for (const auto& value : other) {
            push_back(value);
        }
        return *this;
    }

    unrolled_list& operator=(std::initializer_list<T> ilist) {
        clear();
        for (const auto& value : ilist) {
            push_back(value);
        }
        return *this;
    }

    allocator_type get_allocator() const noexcept {
        return elem_alloc_;
    }

    iterator begin() noexcept {
        return iterator(head_, 0);
    }

    const_iterator begin() const noexcept {
        return const_iterator(head_, 0);
    }

    const_iterator cbegin() const noexcept {
        return const_iterator(head_, 0);
    }

    iterator end() noexcept {
        return iterator(tail_, tail_->size);
    }

    const_iterator end() const noexcept {
        return const_iterator(tail_, tail_->size);
    }

    const_iterator cend() const noexcept {
        return const_iterator(tail_, tail_->size);
    }

    reverse_iterator rbegin() noexcept {
        return reverse_iterator(end());
    }

    const_reverse_iterator rbegin() const noexcept {
        return const_reverse_iterator(end());
    }

    const_reverse_iterator crbegin() const noexcept {
        return const_reverse_iterator(end());
    }

    reverse_iterator rend() noexcept {
        return reverse_iterator(begin());
    }

    const_reverse_iterator rend() const noexcept {
        return const_reverse_iterator(begin());
    }

    const_reverse_iterator crend() const noexcept {
        return const_reverse_iterator(begin());
    }

    reference front() {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        return head_->elements[0];
    }

    const_reference front() const {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        return head_->elements[0];
    }

    reference back() {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        return tail_->elements[tail_->size - 1];
    }

    const_reference back() const {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        return tail_->elements[tail_->size - 1];
    }

    [[nodiscard]] bool empty() const noexcept {
        return size_ == 0;
    }

    size_type size() const noexcept {
        return size_;
    }

    size_type max_size() const noexcept {
        return std::numeric_limits<difference_type>::max();
    }

    void clear() noexcept {
        Node* current = head_;
        while (current) {
            Node* next = current->next;
            destroy_node(current);
            current = next;
        }
        head_ = tail_ = create_node();
        size_ = 0;
    }

    void push_back(const T& value) {
        try {
            Node* target_node = tail_;
            if (tail_->size >= NodeMaxSize) {
                Node* new_node = create_node();
                new_node->prev = tail_;
                tail_->next = new_node;
                tail_ = new_node;
                target_node = new_node;
            }
            ElementAllocTraits::construct(elem_alloc_, &target_node->elements[target_node->size], value);
            ++target_node->size;
            ++size_;
        } catch (...) {
            if (tail_->size == 0 && tail_->prev) {
                Node* prev = tail_->prev;
                prev->next = nullptr;
                destroy_node(tail_);
                tail_ = prev;
            }
            throw;
        }
    }

    void push_back(T&& value) {
        try {
            Node* target_node = tail_;
            if (tail_->size >= NodeMaxSize) {
                Node* new_node = create_node();
                new_node->prev = tail_;
                tail_->next = new_node;
                tail_ = new_node;
                target_node = new_node;
            }
            
            ElementAllocTraits::construct(elem_alloc_, &target_node->elements[target_node->size], std::move(value));
            ++target_node->size;
            ++size_;
        } catch (...) {
            if (tail_->size == 0 && tail_->prev) {
                Node* prev = tail_->prev;
                prev->next = nullptr;
                destroy_node(tail_);
                tail_ = prev;
            }
            throw;
        }
    }

    void pop_back() noexcept {
        if (empty()) return;
        --size_;
        --tail_->size;
        ElementAllocTraits::destroy(elem_alloc_, &tail_->elements[tail_->size]);
        
        if (tail_->size == 0 && head_ != tail_) {
            Node* prev = tail_->prev;
            destroy_node(tail_);
            tail_ = prev;
            if (tail_) {
                tail_->next = nullptr;
            }
        }
    }

    void push_front(const T& value) {
        try {
            if (head_->size >= NodeMaxSize) {
                Node* new_node = create_node();
                new_node->next = head_;
                head_->prev = new_node;
                head_ = new_node;
            }
            
            for (size_t i = head_->size; i > 0; --i) {
                ElementAllocTraits::construct(elem_alloc_, &head_->elements[i], 
                                             std::move(head_->elements[i - 1]));
                ElementAllocTraits::destroy(elem_alloc_, &head_->elements[i - 1]);
            }
            
            ElementAllocTraits::construct(elem_alloc_, &head_->elements[0], value);
            ++head_->size;
            ++size_;
        } catch (...) {
            if (head_->size == 0 && head_->next) {
                Node* next = head_->next;
                next->prev = nullptr;
                destroy_node(head_);
                head_ = next;
            }
            throw;
        }
    }

    void push_front(T&& value) {
        try {
            if (head_->size >= NodeMaxSize) {
                Node* new_node = create_node();
                new_node->next = head_;
                head_->prev = new_node;
                head_ = new_node;
            }
            
            for (size_t i = head_->size; i > 0; --i) {
                ElementAllocTraits::construct(elem_alloc_, &head_->elements[i], 
                                             std::move(head_->elements[i - 1]));
                ElementAllocTraits::destroy(elem_alloc_, &head_->elements[i - 1]);
            }
            
            ElementAllocTraits::construct(elem_alloc_, &head_->elements[0], std::move(value));
            ++head_->size;
            ++size_;
        } catch (...) {
            if (head_->size == 0 && head_->next) {
                Node* next = head_->next;
                next->prev = nullptr;
                destroy_node(head_);
                head_ = next;
            }
            throw;
        }
    }

    void pop_front() noexcept {
        if (empty()) return;
        ElementAllocTraits::destroy(elem_alloc_, &head_->elements[0]);
        for (size_t i = 1; i < head_->size; ++i) {
            ElementAllocTraits::construct(elem_alloc_, &head_->elements[i - 1], 
                                       std::move(head_->elements[i]));
            ElementAllocTraits::destroy(elem_alloc_, &head_->elements[i]);
        }
        --head_->size;
        --size_;
        if (head_->size == 0 && head_ != tail_) {
            Node* next = head_->next;
            destroy_node(head_);
            head_ = next;
            head_->prev = nullptr;
        }
    }

    iterator insert(const_iterator pos, const T& value) {
        return emplace(pos, value);
    }

    iterator insert(const_iterator pos, T&& value) {
        return emplace(pos, std::move(value));
    }

    iterator insert(const_iterator pos, size_type count, const T& value) {
        if (count == 0) {
            return iterator(const_cast<Node*>(pos.node_), pos.index_);
        }
        const auto index = std::distance(cbegin(), pos);
        for (size_type i = 0; i < count; ++i) {
            pos = insert(pos, value);
            ++pos;
        }
        return std::next(begin(), index);
    }

    template<typename InputIt, 
             typename = std::enable_if_t<!std::is_integral_v<InputIt>>>
    iterator insert(const_iterator pos, InputIt first, InputIt last) {
        const auto index = std::distance(cbegin(), pos);
        for (; first != last; ++first) {
            pos = insert(pos, *first);
            ++pos;
        }
        return std::next(begin(), index);
    }

    iterator insert(const_iterator pos, std::initializer_list<T> ilist) {
        return insert(pos, ilist.begin(), ilist.end());
    }

    template<typename... Args>
    iterator emplace(const_iterator pos, Args&&... args) {
        Node* node = const_cast<Node*>(pos.node_);
        size_t index = pos.index_;
        
        if (index == node->size && node == tail_) {
            push_back(T(std::forward<Args>(args)...));
            return iterator(tail_, tail_->size - 1);
        } else if (index == 0 && node == head_) {
            push_front(T(std::forward<Args>(args)...));
            return iterator(head_, 0);
        }
        
        Node* original_node = node;
        size_t original_index = index;
        
        try {
            if (node->size >= NodeMaxSize) {
                if (index == 0 && node->prev && node->prev->size < NodeMaxSize) {
                    node = node->prev;
                    index = node->size;
                } else if (index == node->size && node->next && node->next->size < NodeMaxSize) {
                    node = node->next;
                    index = 0;
                } else {
                    split_node_if_needed(node);
                    if (index > node->size) {
                        index -= node->size;
                        node = node->next;
                    }
                }
            }
            
            T new_element(std::forward<Args>(args)...);
            T* elements_copy = nullptr;
            
            if (index < node->size) {
                elements_copy = ElementAllocTraits::allocate(elem_alloc_, node->size - index);
                for (size_t i = 0; i < node->size - index; ++i) {
                    try {
                        ElementAllocTraits::construct(elem_alloc_, &elements_copy[i], 
                                                      std::move(node->elements[index + i]));
                    } catch (...) {
                        for (size_t j = 0; j < i; ++j) {
                            ElementAllocTraits::destroy(elem_alloc_, &elements_copy[j]);
                        }
                        ElementAllocTraits::deallocate(elem_alloc_, elements_copy, node->size - index);
                        throw;
                    }
                }
                
                for (size_t i = index; i < node->size; ++i) {
                    ElementAllocTraits::destroy(elem_alloc_, &node->elements[i]);
                }
            }
            
            try {
                ElementAllocTraits::construct(elem_alloc_, &node->elements[index], std::move(new_element));
            } catch (...) {
                if (elements_copy) {
                    for (size_t i = 0; i < node->size - index; ++i) {
                        ElementAllocTraits::construct(elem_alloc_, &node->elements[index + i + 1], 
                                                      std::move(elements_copy[i]));
                        ElementAllocTraits::destroy(elem_alloc_, &elements_copy[i]);
                    }
                    ElementAllocTraits::deallocate(elem_alloc_, elements_copy, node->size - index);
                }
                throw;
            }
            
            if (elements_copy) {
                for (size_t i = 0; i < node->size - index; ++i) {
                    try {
                        ElementAllocTraits::construct(elem_alloc_, &node->elements[index + i + 1], 
                                                      std::move(elements_copy[i]));
                    } catch (...) {
                        ElementAllocTraits::destroy(elem_alloc_, &node->elements[index]);
                        for (size_t j = 0; j < i; ++j) {
                            ElementAllocTraits::destroy(elem_alloc_, &node->elements[index + j + 1]);
                        }
                        node->size = index;
                        
                        for (size_t j = 0; j < node->size - index; ++j) {
                            ElementAllocTraits::destroy(elem_alloc_, &elements_copy[j]);
                        }
                        ElementAllocTraits::deallocate(elem_alloc_, elements_copy, node->size - index);
                        throw;
                    }
                    ElementAllocTraits::destroy(elem_alloc_, &elements_copy[i]);
                }
                ElementAllocTraits::deallocate(elem_alloc_, elements_copy, node->size - index);
            }
            
            ++node->size;
            ++size_;
            return iterator(node, index);
            
        } catch (...) {
            throw;
        }
    }

    iterator erase(const_iterator pos) noexcept {
        if (empty() || pos == end()) return end();
        
        Node* node = const_cast<Node*>(pos.node_);
        size_t index = pos.index_;
        
        ElementAllocTraits::destroy(elem_alloc_, &node->elements[index]);
        
        for (size_t i = index + 1; i < node->size; ++i) {
            ElementAllocTraits::construct(elem_alloc_, &node->elements[i - 1], 
                                       std::move(node->elements[i]));
            ElementAllocTraits::destroy(elem_alloc_, &node->elements[i]);
        }
        
        --node->size;
        --size_;
        
        if (node->size == 0 && head_ != tail_) {
            if (node == head_) {
                head_ = node->next;
                head_->prev = nullptr;
                destroy_node(node);
                return iterator(head_, 0);
            } else if (node == tail_) {
                tail_ = node->prev;
                tail_->next = nullptr;
                destroy_node(node);
                return end();
            } else {
                Node* prev = node->prev;
                Node* next = node->next;
                prev->next = next;
                next->prev = prev;
                destroy_node(node);
                return iterator(next, 0);
            }
        }
        
        if (index < node->size) {
            return iterator(node, index);
        } else if (node->next) {
            return iterator(node->next, 0);
        } else {
            return end();
        }
    }

    iterator erase(const_iterator first, const_iterator last) noexcept {
        if (first == last) return iterator(const_cast<Node*>(last.node_), last.index_);
        
        size_t count = 0;
        auto it = first;
        while (it != last && it != end()) {
            ++count;
            ++it;
        }
        
        iterator result(const_cast<Node*>(first.node_), first.index_);
        for (size_t i = 0; i < count; ++i) {
            if (result == end()) break;
            result = erase(first);
            first = result;
        }
        
        return result;
    }

    bool operator==(const unrolled_list& other) const {
        if (size_ != other.size_) {
            return false;
        }
        auto it1 = begin();
        auto it2 = other.begin();
        while (it1 != end() && it2 != other.end()) {
            if (*it1 != *it2) {
                return false;
            }
            ++it1;
            ++it2;
        }
        return true;
    }

    bool operator!=(const unrolled_list& other) const {
        return !(*this == other);
    }
};