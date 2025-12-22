// Copyright 2025 <Sparta>
#include <iostream>
#include <string>
#include <vector>
#include "PotionRecipe.h"
#include "StockManager.h"

PotionRecipe::PotionRecipe(const std::string& name,
    const std::vector<std::string>& ingredients)
    : potionName(name), ingredients(ingredients) {
    // 스톡 초기화
    StockManager::getInstance()->initializeStock(name);
}

void PotionRecipe::printPotionRecipeInfo() const {
    std::cout << "- 물약 이름: " << potionName << std::endl;
    std::cout << "  > 필요 재료: ";

    // 재료 목록을 순회하며 출력
    for (size_t i = 0; i < ingredients.size(); ++i) {
        std::cout << ingredients[i];
        // 마지막 재료가 아니면 쉼표로 구분
        if (i < ingredients.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "\n";
}

const std::string& PotionRecipe::getPotionName() const {
    return potionName;
}

const std::vector<std::string>& PotionRecipe::getIngredients() const {
    return ingredients;
}

// StockManager 사용
const int PotionRecipe::getStockCount() const {
    return StockManager::getInstance()->getStock(potionName);
}

const int PotionRecipe::getMaxStockCount() const {
    return StockManager::getInstance()->getMaxStock();
}

bool PotionRecipe::dispensePotion() {
    return StockManager::getInstance()->dispensePotion(potionName);
}
void PotionRecipe::returnPotion() {
    StockManager::getInstance()->returnPotion(potionName);
}
