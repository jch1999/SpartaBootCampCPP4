// Copyright 2025 <Sparta>
#include <iostream>
#include <vector>
#include <string>
#include "AlchemyWorkshop.h"
#include "PotionRecipe.h"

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

const std::vector<PotionRecipe>& AlchemyWorkshop::getAllRecipes() const {
    return recipes;
}

int AlchemyWorkshop::chooseFindMethod() {
    int choice = 0;
    while (true) {
        std::cout << "1) 포션 이름으로 검색  2) 재료 이름으로 검색\n :";
        std::cin >> choice;

        if (std::cin.fail() || (choice > 2 || choice < 1)) {
            std::cout << "잘못된 입력입니다!\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        break;
    }
    return choice;
}

bool AlchemyWorkshop::findByName(const std::string& name) const {
    std::cout << "====== 표션 이름으로 레시피 검색중 : " << name << "======\n";

    for (const PotionRecipe& recipe : recipes) {
        if (recipe.getPotionName() != name) continue;
        std::cout << "레시피를 발견했습니다.\n";
        recipe.printPotionRecipeInfo();
        return true;
    }
    std::cout << "해당 레시피가 존재하지 않습니다.\n";
    std::cout << "---------------------------\n\n";
    return false;
}

bool AlchemyWorkshop::findByName(const std::string& name,
    PotionRecipe& outRecipe) const {
    std::cout << "====== 표션 이름으로 레시피 검색중 : " << name << "======\n";

    for (const PotionRecipe& recipe : recipes) {
        if (recipe.getPotionName() != name) continue;
        std::cout << "레시피를 발견했습니다.\n";
        recipe.printPotionRecipeInfo();
        outRecipe = recipe;
        return true;
    }
    std::cout << "해당 레시피가 존재하지 않습니다.\n";
    std::cout << "---------------------------\n\n";
    return false;
}

bool AlchemyWorkshop::findByIngredient(const std::string& ingredient) const {
    auto iter = ingredientMap.find(ingredient);

    std::cout << "====== 제료로 레시피 검색중 : " << ingredient << "======\n";

    if (iter == ingredientMap.end()) {
        std::cout
            << "===== 해당 제료를 사용하는 레시피가"
            <<" 존재하지 않습니다. =====\n\n";
        return false;
    } else {
        std::cout << "===== " << ingredient
            << "를 사용하는 레시피 목룍. =====\n";
        const std::vector<PotionRecipe>& recipes = iter->second;
        for (const PotionRecipe& recipe : recipes) {
            recipe.printPotionRecipeInfo();
            std::cout << "\n----------------------------------\n";
        }
        return true;
    }
}

bool AlchemyWorkshop::findByIngredient(const std::string& ingredient,
    std::vector<PotionRecipe>& outRecipes) const {
    auto iter = ingredientMap.find(ingredient);

    std::cout << "====== 제료로 레시피 검색중 : " << ingredient << "======\n";

    if (iter == ingredientMap.end()) {
        std::cout
            << "===== 해당 제료를 사용하는 레시피가"
            << " 존재하지 않습니다. =====\n\n";
        return false;
    } else {
        std::cout << "===== " << ingredient
            << "를 사용하는 레시피 목룍. =====\n";
        const std::vector<PotionRecipe>& recipes = iter->second;
        for (const PotionRecipe& recipe : recipes) {
            recipe.printPotionRecipeInfo();
            std::cout << "\n----------------------------------\n";
        }
        outRecipes = recipes;
    }
    return true;
}

void AlchemyWorkshop::dispensePotionByName(std::string& potionName) {
    PotionRecipe recipe("", std::vector<std::string>());
    if (findByName(potionName, recipe)) {
        const int& stock = recipe.getStockCount();
        if (stock == 0) {
            std::cout << "재고가 없습니다.\n";
            return;
        }

        int choice = 0;
        if (stock > 0) {
            while (true) {
                std::cout << "재고가 " << stock
                    << "개 남아있습니다. 지급받으시겠습니까?\n";
                std::cout << "1. YES, 2. NO : ";
                std::cin >> choice;

                if (std::cin.fail() || (choice > 2 || choice < 1)) {
                    std::cout << "잘못된 입력입니다.\n";
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    continue;
                } else if (choice == 1) {
                    recipe.dispensePotion();
                } else {
                    std::cout << "포션 지급을 취소했습니다.\n";
                }
                break;
            }
        }
    }
}

bool AlchemyWorkshop::dispensePotionByIngredient(std::string& ingredient) {
    std::vector<PotionRecipe> recipes;
    if (findByIngredient(ingredient, recipes)) {
        int choice = 0;
        while (true) {
            for (int i = 0; i < recipes.size(); ++i) {
                if (recipes[i].getStockCount()
                    <= recipes[i].getMaxStockCount()) {
                    std::cout << i + 1 << ". "
                        << recipes[i].getPotionName();
                    std::cout << " 재고 " << recipes[i].getStockCount()
                        << "개\n";
                }
            }
            std::cout << "0. 취소하기\n";
            std::cout << "어떤 포션을 지급받으시겠습니까? : ";
            std::cin >> choice;

            if (std::cin.fail() || choice<1 || choice>recipes.size()) {
                std::cout << "잘못된 입력입니다.\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                continue;
            } else if (choice == 0) {
                std::cout << "포션 지급을 취소합니다.\n";
            } else if (recipes[choice - 1].getStockCount() == 0) {
                std::cout << "재고가 없습니다.\n";
            } else {
                recipes[choice - 1].dispensePotion();
                return true;
            }
            break;
        }
    }
    return false;
}

void AlchemyWorkshop::returnPotionByName(std::string& potionName) {
    PotionRecipe recipe("", std::vector<std::string>());
    if (findByName(potionName, recipe)) {
        const int& stock = recipe.getStockCount();
        int choice = 0;
        if (stock < recipe.getMaxStockCount()) {
            while (true) {
                std::cout << "재고가 " << stock
                    << "개 남아있습니다. 반환겠습니까?\n";
                std::cout << "1. YES, 2. NO : ";
                std::cin >> choice;

                if (std::cin.fail() || (choice > 2 || choice < 1)) {
                    std::cout << "잘못된 입력입니다.\n";
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    continue;
                } else if (choice == 1) {
                    recipe.returnPotion();
                } else {
                    std::cout << "포션 반환을 취소했습니다.\n";
                }

                break;
            }
        }
    }
}

void AlchemyWorkshop::returnPotionByIngredient(std::string& ingredient) {
    std::vector<PotionRecipe> recipes;
    if (findByIngredient(ingredient, recipes)) {
        int choice = 0;
        while (true) {
            for (int i = 0; i < recipes.size(); ++i) {
                if (recipes[i].getStockCount()
                    < recipes[i].getMaxStockCount()) {
                    std::cout << i + 1 << ". "
                        << recipes[i].getPotionName();
                    std::cout << " 재고 " << recipes[i].getStockCount()
                        << "개\n";
                }
            }
            std::cout << "0. 취소하기\n";
            std::cout << "어떤 포션을 반환하시겠습니까? : ";
            std::cin >> choice;

            if (std::cin.fail() || (choice<1 || choice>recipes.size())) {
                std::cout << "잘못된 입력입니다.\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                continue;
            } else if (choice == 0) {
                std::cout << "포션 반환을 취소합니다.\n";
            } else if (recipes[choice - 1].getStockCount()
                == recipes[choice - 1].getMaxStockCount()) {
                std::cout << "재고가 가득합니다.\n";
            } else {
                recipes[choice - 1].returnPotion();
            }
            break;
        }
    }
}
