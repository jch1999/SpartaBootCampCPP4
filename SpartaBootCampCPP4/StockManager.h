// Copyright 2025 <Sparta>
#pragma once
#include <map>
#include <string>

class StockManager {  // 싱글톤 패턴 적용
 private:
    StockManager();
    ~StockManager();

 public:
     static StockManager* getInstance();
     void initializeStock(std::string potionName);
     bool dispensePotion(std::string potionName);
     void returnPotion(std::string potionName);
     const int& getStock(std::string potionName) const;
     const int getMaxStock() const;
     const bool checkPotion(std::string potionName) const;

 private:
     static StockManager* instance;
    std::map<std::string, int> potionStock;
    const int MAX_STOCK = 3;
};
