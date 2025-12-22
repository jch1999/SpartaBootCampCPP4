// Copyright 2025 <Sparta>
#pragma once
#include <string>
#include <vector>

class PotionRecipe {
 public:
    PotionRecipe(const std::string& name,
        const std::vector<std::string>& ingredients);
    void printPotionRecipeInfo() const;

    const std::string& getPotionName() const;
    const std::vector<std::string>& getIngredients() const;

    // StockManager 사용
    const int getStockCount() const;
    const int getMaxStockCount() const;
    bool dispensePotion();
    void returnPotion();

 private:
    std::string potionName;
    std::vector<std::string> ingredients;
};
