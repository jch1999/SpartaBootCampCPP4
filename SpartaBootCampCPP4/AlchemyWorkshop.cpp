// Copyright 2025 <Sparta>
#include <iostream>
#include <vector>
#include <string>
#include "AlchemyWorkshop.h"

void AlchemyWorkshop::addRecipe(const std::string& name,
    const std::vector<std::string> ingredients) {
    recipes.emplace_back(name, ingredients);

    // 재료 - 포션 맵핑
    for (const std::string& ingredient : ingredients) {
        if (ingredientMap.find(ingredient) == ingredientMap.end()) {
            ingredientMap.emplace(ingredient, std::vector<PotionRecipe>());
        }

        ingredientMap[ingredient].emplace_back(name, ingredients);
    }

    std::cout << ">> 새로운 레시피 '" << name
        << "'이(가) 추가되었습니다." << std::endl;
}

void AlchemyWorkshop::displayAllRecipes() const {
    if (recipes.empty()) {
        std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
        return;
    }

    std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
    for (size_t i = 0; i < recipes.size(); ++i) {
        recipes[i].printPotionRecipeInfo();
        std::cout << std::endl;
    }
    std::cout << "---------------------------\n\n";
}

void AlchemyWorkshop::searchByName(const std::string& name) const {
    std::cout << "====== 표션 이름으로 레시피 검색중 : " << name << "======\n";

    for (const PotionRecipe& recipe : recipes) {
        if (recipe.getPotionName() != name) continue;
        std::cout << "레시피를 발견했습니다.\n";
        recipe.printPotionRecipeInfo();
        return;
    }
    std::cout << "해당 레시피가 존재하지 않습니다.\n";
    std::cout << "---------------------------\n\n";
}

void AlchemyWorkshop::searchByIngredient(const std::string& ingredient) const {
    auto iter = ingredientMap.find(ingredient);

    std::cout << "====== 제료로 레시피 검색중 : " << ingredient << "======\n";

    if (iter == ingredientMap.end()) {
        std::cout
            << "===== 해당 제료를 사용하는 레시피가"
            <<" 존재하지 않습니다. =====\n\n";
    } else {
        std::cout << "===== " << ingredient
            << "를 사용하는 레시피 목룍. =====\n";
        const std::vector<PotionRecipe>& recipes = iter->second;
        for (const PotionRecipe& recipe : recipes) {
            recipe.printPotionRecipeInfo();
            std::cout << "\n----------------------------------\n";
        }
    }
}

