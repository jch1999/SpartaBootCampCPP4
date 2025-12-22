// Copyright 2025 <Sparta>
#include <iostream>
#include <map>
#include <string>
#include "StockManager.h"

StockManager* StockManager::instance = nullptr;

StockManager::StockManager() {
}

StockManager::~StockManager() {
}

StockManager* StockManager::getInstance() {
    if (instance == nullptr) {
        instance = new StockManager();
    }
    return instance;
}

void StockManager::initializeStock(std::string potionName) {
    if (!checkPotion(potionName)) {
        std::cout << "포션 정보가 이미 존재합니다.\n";
        std::cout << "재고 초기화에 실패했습니다.\n";
    }
    potionStock[potionName] = MAX_STOCK;
}

bool StockManager::dispensePotion(std::string potionName) {
    if (checkPotion(potionName) && potionStock[potionName] > 0) {
        --potionStock[potionName];
        std::cout << potionName << "을 배급합니다.\n"
            << "남은 재고 수: " << potionStock[potionName] << "\n";
    }
    return false;
}

void StockManager::returnPotion(std::string potionName) {
    if (checkPotion(potionName) && potionStock[potionName] < MAX_STOCK) {
        ++potionStock[potionName];
        std::cout << potionName << "을(를) 반환받았습니다.\n"
            << "재고수가 " << potionStock[potionName]
            << "개로 증가했습니다.\n";
        return;
    }
    std::cout << "반환이 실패했습니다.\n";
}

const int& StockManager::getStock(std::string potionName) const {
    if (checkPotion(potionName)) {
        return potionStock.at(potionName);
    }
}

const int StockManager::getMaxStock() const {
    return MAX_STOCK;
}

const bool StockManager::checkPotion(std::string potionName) const {
    if (potionStock.find(potionName) == potionStock.end()) {
        std::cout << "해당 포션 정보가 존재하지 않습니다.\n";
        return false;
    }
    return true;
}
