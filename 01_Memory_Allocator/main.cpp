#include <iostream>
#include <cstdint> 

struct BlockHeader {
    size_t size;       
    bool is_free;       
    BlockHeader* next;   
};


class SimpleAllocator {
private:
    //  (SRAM) static -> 1 КБ
    static const size_t HEAP_SIZE = 1024; 
    uint8_t memory_pool[HEAP_SIZE];
    
    BlockHeader* head; // !START!

public:
    SimpleAllocator() {
        head = reinterpret_cast<BlockHeader*>(memory_pool);
        head->size = HEAP_SIZE - sizeof(BlockHeader);
        head->is_free = true;
        head->next = nullptr;
    }


    void* allocate(size_t requested_size) {
        
        BlockHeader* curr = head;

        while (curr != nullptr) {
            if (curr->is_free && curr->size >= requested_size) {
                break; 
            }
            curr = curr->next;
        }
        if (curr == nullptr) {
            return nullptr; 
        }
        curr->is_free = false;
        
        return reinterpret_cast<void*>(curr+1);
    
        
    }

    void free(void* ptr) {
        if (ptr == nullptr){
            return;
        }

        BlockHeader* header = reinterpret_cast<BlockHeader*>(ptr)-1;

        header -> is_free = true;
    }

    void coalesce() {
    BlockHeader* curr = head;

    while (curr != nullptr && curr->next != nullptr) {
        
        if (curr->is_free && curr->next->is_free) {
            curr->size += sizeof(BlockHeader) + curr->next->size;
            curr->next = curr->next->next;
            
        } else {
            curr = curr->next;
        }
    }
}
};

int main() {
    
    SimpleAllocator myAlloc;
    
    int* p1 = static_cast<int*>(myAlloc.allocate(sizeof(int)));
    if (p1) {
        *p1 = 42;
        std::cout << "Allocated: " << *p1 << std::endl;
        myAlloc.free(p1);
    }

    return 0;
}