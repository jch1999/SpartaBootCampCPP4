// Copyright 2025 <Sparta> // NOLINT

#include <iostream>
#include <vector>
#include <string>
#include "AlchemyWorkshop.h"

int main() {
    AlchemyWorkshop myWorkshop;

    while (true) {
        std::cout << "⚗️ 연금술 공방 관리 시스템" << std::endl;
        std::cout << "1. 레시피 추가" << std::endl;
        std::cout << "2. 모든 레시피 출력" << std::endl;
        std::cout << "3. 레시피 검색" << std::endl;
        std::cout << "4. 포션 지급" << std::endl;
        std::cout << "5. 포션 반납" << std::endl;
        std::cout << "6. 종료" << std::endl;
        std::cout << "선택: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cout << "잘못된 입력입니다. 숫자를 입력해주세요." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            std::string name;
            std::cout << "물약 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            // 여러 재료를 입력받기 위한 로직
            std::vector<std::string> ingredients_input;
            std::string ingredient;
            std::cout << "필요한 재료들을 입력하세요."
                << "(입력 완료 시 '끝' 입력" << std::endl;

            while (true) {
                std::cout << "재료 입력: ";
                std::getline(std::cin, ingredient);
                std::cout << ingredient << std::endl;

                // 사용자가 '끝'을 입력하면 재료 입력 종료
                if (ingredient == "끝") {
                    break;
                } else if (ingredient == "") {
                    std::cout << "아무것도 입력하지 않았습니다."
                        << "다시 입력해 주세요\n";
                    continue;
                }
                ingredients_input.push_back(ingredient);
            }

            // 입력받은 재료가 하나 이상 있을 때만 레시피 추가
            if (!ingredients_input.empty()) {
                myWorkshop.addRecipe(name, ingredients_input);
            } else {
                std::cout
                    << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다."
                    << std::endl;
            }
        } else if (choice == 2) {
            myWorkshop.displayAllRecipes();
        } else if (choice == 3) {
            choice = myWorkshop.chooseFindMethod();
            std::string name;

            if (choice == 1) {
                std::cout << "포션 이름을 입력하세요.: ";
                std::cin >> name;
                myWorkshop.findByName(name);
            } else {
                std::cout << "재료를 입력하세요.: ";
                std::cin >> name;
                myWorkshop.findByIngredient(name);
            }
        } else if (choice == 4) {
            choice = myWorkshop.chooseFindMethod();
            std::string name;

            if (choice == 1) {
                std::cout << "포션 이름을 입력하세요.: ";
                std::cin >> name;
                myWorkshop.dispensePotionByName(name);
            } else {
                std::cout << "재료를 입력하세요.: ";
                std::cin >> name;
                myWorkshop.dispensePotionByIngredient(name);
            }
        } else if (choice == 5) {
            choice = myWorkshop.chooseFindMethod();
            std::string name;

            if (choice == 1) {
                std::cout << "포션 이름을 입력하세요.: ";
                std::cin >> name;
                myWorkshop.returnPotionByName(name);
            } else {
                std::cout << "재료를 입력하세요.: ";
                std::cin >> name;
                myWorkshop.returnPotionByIngredient(name);
            }
        } else if (choice == 6) {
            std::cout << "공방 문을 닫습니다..." << std::endl;
            break;
        } else {
            std::cout << "잘못된 선택입니다. 다시 시도하세요." << std::endl;
        }
        std::cout << "\n\n";
    }
    return 0;
}
