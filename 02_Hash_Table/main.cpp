#include <iostream>
#include <cstring> 

struct HashItem {
    int key;
    bool is_occupied; 
    bool is_deleted;
    char value[5];   
};

class EmbeddedHashTable {
private:
    static const int TABLE_SIZE = 10;
    HashItem table[TABLE_SIZE]; 

public:
    EmbeddedHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i].is_occupied = false;
            table[i].is_deleted = false;
        }
    }

    bool isEmpty() const {
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i].is_occupied) return false;
        }
        return true;
    }

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

    void insertItem(int key, const char* value) {
        int index = hashFunction(key);
        int attempts = 0; 

        while(table[index].is_occupied){
            if (table[index].key == key){
                break;
            }
            if (attempts >= TABLE_SIZE){
                std::cout<<"Error:Full"<<std::endl;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            attempts++;
        }
        table[index].key = key;
        table[index].is_occupied = true;
        strncpy(table[index].value, value, sizeof(table[index].value) - 1);

        table[index].value[sizeof(table[index].value) - 1] = '\0';
    
    }
    
    void printTable() const {
    std::cout << "--- Table ---" << std::endl;
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].is_occupied) {
            std::cout << "Ind " << i << ": key = " << table[i].key 
                      << ", Value = " << table[i].value << std::endl;
        } else {
            std::cout << "Ind " << i << ": [Free]" << std::endl;
        }
    }
    std::cout << "------------------------\n" << std::endl;
    }

    const char* searchTable(int key) {
    int index = hashFunction(key);
    int attempts = 0;

    while ((table[index].is_occupied || table[index].is_deleted) && attempts < TABLE_SIZE) {
        if (table[index].is_occupied && table[index].key == key) {
            return table[index].value; 
        }
        index = (index + 1) % TABLE_SIZE;
        attempts++;
    }

    return nullptr; 
}
    void removeItem(int key) {
    int index = hashFunction(key);
    int attempts = 0;

    while ((table[index].is_occupied || table[index].is_deleted) && attempts < TABLE_SIZE) {
        
        if (table[index].is_occupied && table[index].key == key) {
            table[index].is_occupied = false; 
            table[index].is_deleted = true; 

            std::cout << "Element with key" << key << " deleted." << std::endl;
            return;
        }

        index = (index + 1) % TABLE_SIZE;
        attempts++;
    }

    std::cout << "Warn: Element with key " << key << " is miss." << std::endl;
}};


int main() {
    EmbeddedHashTable myTable;

    std::cout << "Table free? " << (myTable.isEmpty() ? "Yea" : "Nope") << std::endl;

    myTable.insertItem(1, "Sensor_Temp"); 
    myTable.insertItem(2, "Sensor_Pres"); 

    myTable.insertItem(15, "Gyro_X");    
    myTable.insertItem(25, "Gyro_Y");     
    myTable.insertItem(35, "Gyro_Z");     

    myTable.insertItem(15, "Gyro_X_NEW"); 

    myTable.printTable();

    return 0;
}