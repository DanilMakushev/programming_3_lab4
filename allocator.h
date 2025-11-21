#pragma once

#include <iostream>
#include <memory>
#include <vector>


class SimplePool {
public:
    explicit SimplePool(size_t PoolSize = 1000)
        : PoolSize(PoolSize)
    {
        std::cout << "\nPool will be created on " << PoolSize << " bytes\n";
        addBlock(); // создаём блок
    }

    ~SimplePool() {
        // При разрушении все блоки автоматически освобождаются (unique_ptr)
        blocks.clear();
        Pools.clear();
        freeList.clear();
        std::cout << "\nPool will be cleared\n";
    }

    void* allocate(size_t n) {
        // 1. Сначала ищем подходящий участок в freeList
        for (auto it = freeList.begin(); it != freeList.end(); ++it) {
            if (it->size >= n) {
                void* ptr = it->ptr;
                freeList.erase(it);
                std::cout << "\nUse memory from freeleis\n";
                return ptr;
            }
        }

        // 2. Проверяем место в последнем блоке текущего пула
        if (!blocks.empty() && offset + n <= PoolSize) {
            char* ptr = blocks.back().get() + offset;
            offset += n;
            std::cout << "\nUse last block for write data\n";
            return ptr;
        }

        // 3. Создаём новый блок внутри этого пула
        if (offset + n > PoolSize) {
            addBlock();
            if (n <= PoolSize) {
                char* ptr = blocks.back().get() + offset;
                offset += n;
                std::cout << "\nNew block will be created\n";
                return ptr;
            } else {
                // 4. Попытаться выделить из уже созданных пулов
                for (auto& p : Pools) {
                    void* ptr = p->allocate(n);
                    if (ptr) return ptr;
                }
            }
        }
        // 5. Если новый блок не вмещает, то создаём новый SimplePool
        Pools.emplace_back(std::make_unique<SimplePool>(n*1.5 > PoolSize ? n*1.5 : PoolSize));
        return Pools.back()->allocate(n);
    }

    void deallocate(void* p, size_t n) noexcept {
        // Просто сохраняем участок в freeList для будущих allocate
        std::cout << "\nfreelist will be updated\n";
        freeList.push_back({p, n});
    }

private:
    size_t PoolSize;
    size_t offset = 0;
    std::vector<std::unique_ptr<char[]>> blocks;

    struct FreeChunk {
        void* ptr; // указатель на начало свободного участка
        size_t size; // размер свободного участка в байтах
    };
    std::vector<FreeChunk> freeList;

    std::vector<std::unique_ptr<SimplePool>> Pools; // дополнительные пулы

    void addBlock() {
        blocks.emplace_back(std::make_unique<char[]>(PoolSize));
        offset = 0;
    }
};


template <typename T>
class PoolAllocator {
public:
    using value_type = T;

    // Конструктор принимает ссылку на SimplePool
    explicit PoolAllocator(SimplePool& pool) noexcept
        : pool(&pool) {}

    // Конструктор для rebind
    template <typename U>
    PoolAllocator(const PoolAllocator<U>& other) noexcept
        : pool(other.pool) {}

    // Выделение памяти для n объектов T
    T* allocate(std::size_t n) {
        // Используем allocate SimplePool
        return static_cast<T*>(pool->allocate(n * sizeof(T)));
    }

    // Освобождение памяти для n объектов T
    void deallocate(T* p, std::size_t n) noexcept {
        pool->deallocate(p, n * sizeof(T));
    }

    // Стандартная структура rebind
    template <typename U>
    struct rebind {
        using other = PoolAllocator<U>;
    };

    // Оператор сравнения
    bool operator==(const PoolAllocator& other) const noexcept {
        return pool == other.pool;
    }

    bool operator!=(const PoolAllocator& other) const noexcept {
        return !(*this == other);
    }

    SimplePool* pool;
};