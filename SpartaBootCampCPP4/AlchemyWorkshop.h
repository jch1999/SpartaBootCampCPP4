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
     int chooseFindMethod();

     bool findByName(const std::string& name) const;
     bool findByName(const std::string& name, PotionRecipe& outRecipe) const;

     bool findByIngredient(const std::string& ingredient) const;
     bool findByIngredient(const std::string& ingredient
         , std::vector<PotionRecipe>& outRecipes) const;
     const std::vector<PotionRecipe>& getAllRecipes() const;

     void dispensePotionByName(std::string& potionName);
     bool dispensePotionByIngredient(std::string& ingredient);
     void returnPotionByName(std::string& potionName);
     void returnPotionByIngredient(std::string& ingredient);

 private:
        std::vector<PotionRecipe> recipes;
        std::unordered_map<std::string,
            std::vector<PotionRecipe>> ingredientMap;
};
