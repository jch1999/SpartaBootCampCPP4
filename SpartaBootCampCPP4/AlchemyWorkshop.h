// Copyright 2025 <Sparta>
#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include "PotionRecipe.h"

class AlchemyWorkshop {
 public:
     // emplace_back 형식으로 추가
     void addRecipe(const std::string& name,
         const std::vector<std::string> ingredients);
     void displayAllRecipes() const;
     void searchByName(const std::string& name) const;
     void searchByIngredient(const std::string& ingredient) const;

 private:
        std::vector<PotionRecipe> recipes;
        std::unordered_map<std::string,
            std::vector<PotionRecipe>> ingredientMap;
};
