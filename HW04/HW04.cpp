#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

// 1. 데이터 클래스: 물약 레시피 정보만 담습니다.
class PotionRecipe
{
public:
    std::string potionName;
    std::vector<std::string> ingredients;

    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName(name), ingredients(ingredients) {
    }
};

// 2. 레시피 관리자: 레시피 추가 및 검색 로직만 전담합니다.
class RecipeManager
{
private:
    std::vector<PotionRecipe> recipes;

public:
    void addRecipe(const PotionRecipe& recipe)
    {
        recipes.push_back(recipe);
    }

    const std::vector<PotionRecipe>& getAllRecipes() const
    {
        return recipes;
    }

    bool recipeExists(const std::string& name) const
    {
        for (const auto& recipe : recipes)
        {
            if (recipe.potionName == name) return true;
        }
        return false;
    }

    // 이름 또는 재료로 검색하여 일치하는 모든 레시피를 반환합니다.
    std::vector<PotionRecipe> search(const std::string& keyword) const
    {
        std::vector<PotionRecipe> results;
        for (const auto& recipe : recipes)
        {
            // 1. 이름이 일치하는 경우
            if (recipe.potionName == keyword)
            {
                results.push_back(recipe);
                continue;
            }
            // 2. 재료 목록에 포함된 경우
            auto it = std::find(recipe.ingredients.begin(), recipe.ingredients.end(), keyword);
            if (it != recipe.ingredients.end())
            {
                results.push_back(recipe);
            }
        }
        return results;
    }
};

// 3. 재고 관리자: 물약의 수량 증감 및 한도 로직만 전담합니다.
class StockManager
{
private:
    std::map<std::string, int> stocks;
    const int MAX_STOCK = 3;     // 최대 재고 한도
    const int DEFAULT_STOCK = 3; // 초기 지급 재고

public:
    void initializeStock(const std::string& potionName)
    {
        stocks[potionName] = DEFAULT_STOCK;
    }

    int getStock(const std::string& potionName) const
    {
        auto it = stocks.find(potionName);
        if (it != stocks.end())
        {
            return it->second;
        }
        return 0;
    }

    // 재고 감소 (지급)
    bool dispensePotion(const std::string& potionName)
    {
        if (stocks[potionName] > 0)
        {
            stocks[potionName]--;
            return true;
        }
        return false;
    }

    // 재고 증가 (반환)
    bool returnPotion(const std::string& potionName)
    {
        if (stocks[potionName] < MAX_STOCK)
        {
            stocks[potionName]++;
            return true;
        }
        return false;
    }
};

// 4. 메인 시스템: 두 매니저를 활용하여 사용자와 상호작용합니다.
class AlchemyWorkshop
{
private:
    RecipeManager recipeManager;
    StockManager stockManager;

    // 중복 제거를 위한 내부 출력 함수
    void printRecipe(const PotionRecipe& recipe) const
    {
        std::cout << "- [" << recipe.potionName << "] (현재 재고: "
            << stockManager.getStock(recipe.potionName) << "개)\n";
        std::cout << "  > 필요 재료: ";
        for (size_t i = 0; i < recipe.ingredients.size(); ++i)
        {
            std::cout << recipe.ingredients[i];
            if (i < recipe.ingredients.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";
    }

public:
    void addNewRecipe(const std::string& name, const std::vector<std::string>& ingredients)
    {
        if (recipeManager.recipeExists(name))
        {
            std::cout << ">> [오류] 이미 존재하는 물약 이름입니다.\n";
            return;
        }

        recipeManager.addRecipe(PotionRecipe(name, ingredients));
        stockManager.initializeStock(name); // 초기 재고 3개 자동 설정
        std::cout << ">> 새로운 레시피 등록 완료: " << name << " (초기 재고 3개 지급)\n";
    }

    void displayWarehouse() const
    {
        const auto& recipes = recipeManager.getAllRecipes();
        if (recipes.empty())
        {
            std::cout << "아직 창고에 등록된 레시피가 없습니다.\n";
            return;
        }

        std::cout << "\n--- [ 전체 창고 목록 및 재고 ] ---\n";
        for (const auto& recipe : recipes)
        {
            printRecipe(recipe);
        }
        std::cout << "----------------------------------\n";
    }

    void searchAndDispense(const std::string& keyword)
    {
        std::vector<PotionRecipe> results = recipeManager.search(keyword);

        if (results.empty())
        {
            std::cout << ">> '" << keyword << "'(으)로 검색된 물약이나 재료가 없습니다.\n";
            return;
        }

        std::cout << "\n--- [ 검색 결과 ] ---\n";
        for (const auto& recipe : results)
        {
            printRecipe(recipe);
        }
        std::cout << "---------------------\n";

        // 지급 단계로 자연스럽게 연결
        std::cout << "모험가에게 지급할 물약 이름을 정확히 입력하세요 (취소하려면 '취소'): ";
        std::string targetName;
        std::getline(std::cin, targetName);

        if (targetName == "취소")
        {
            std::cout << ">> 지급을 취소합니다.\n";
            return;
        }

        // 입력한 이름이 방금 검색한 결과 목록에 존재하는지 검증
        bool isValidTarget = false;
        for (const auto& recipe : results)
        {
            if (recipe.potionName == targetName)
            {
                isValidTarget = true;
                break;
            }
        }

        if (!isValidTarget)
        {
            std::cout << ">> [오류] 검색 결과에 없는 물약입니다. 지급을 취소합니다.\n";
            return;
        }

        // 재고 확인 및 지급 처리
        if (stockManager.dispensePotion(targetName))
        {
            std::cout << ">> [지급 완료] 모험가에게 '" << targetName << "'을(를) 주었습니다.\n";
            std::cout << ">> (남은 재고: " << stockManager.getStock(targetName) << "개)\n";
        }
        else
        {
            std::cout << ">> [지급 실패] '" << targetName << "'의 재고가 부족하여 줄 수 없습니다.\n";
        }
    }

    void processReturn(const std::string& potionName)
    {
        if (!recipeManager.recipeExists(potionName))
        {
            std::cout << ">> [오류] 창고에 등록되지 않은 물약 이름입니다.\n";
            return;
        }

        if (stockManager.returnPotion(potionName))
        {
            std::cout << ">> [반환 완료] 모험가로부터 '" << potionName << "'을(를) 돌려받았습니다.\n";
            std::cout << ">> (현재 재고: " << stockManager.getStock(potionName) << "개)\n";
        }
        else
        {
            std::cout << ">> [반환 실패] 해당 물약의 재고가 이미 꽉 찼습니다. (최대 3개)\n";
        }
    }
};

int main()
{
    AlchemyWorkshop workshop;

    while (true)
    {
        std::cout << "\n=== 연금술 공방 관리 시스템 ===\n";
        std::cout << "1. 레시피 추가\n";
        std::cout << "2. 창고 전체 조회\n";
        std::cout << "3. 물약 검색 및 지급\n";
        std::cout << "4. 물약 공병 반환\n";
        std::cout << "5. 종료\n";
        std::cout << "메뉴 선택: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail())
        {
            std::cout << "잘못된 입력입니다. 숫자를 입력해주세요.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore(10000, '\n');

        if (choice == 1)
        {
            std::string name;
            std::cout << "물약 이름: ";
            std::getline(std::cin, name);

            if (name.empty() || name == " ") {
                std::cout << ">> [오류] 물약 이름은 비어있을 수 없습니다.\n";
                continue;
            }

            std::vector<std::string> ingredients;
            std::string ingredient;
            std::cout << "필요 재료 입력 (종료하려면 '끝' 입력):\n";

            while (true)
            {
                std::cout << "재료 입력: ";
                std::getline(std::cin, ingredient);
                if (ingredient == "끝") break;
                if (!ingredient.empty() && ingredient != " ")
                {
                    ingredients.push_back(ingredient);
                }
            }

            if (!ingredients.empty()) workshop.addNewRecipe(name, ingredients);
            else std::cout << ">> 재료가 없어 취소합니다.\n";
        }
        else if (choice == 2)
        {
            workshop.displayWarehouse();
        }
        else if (choice == 3)
        {
            std::string keyword;
            std::cout << "검색어(물약 이름 또는 재료) 입력: ";
            std::getline(std::cin, keyword);
            if (!keyword.empty()) workshop.searchAndDispense(keyword);
            else std::cout << ">> [오류] 검색어를 입력해야 합니다.\n";
        }
        else if (choice == 4)
        {
            std::string returnName;
            std::cout << "반환받을 물약 이름: ";
            std::getline(std::cin, returnName);
            if (!returnName.empty()) workshop.processReturn(returnName);
            else std::cout << ">> [오류] 반환받을 물약 이름을 입력해야 합니다.\n";
        }
        else if (choice == 5)
        {
            std::cout << "공방 문을 닫습니다.\n";
            break;
        }
        else
        {
            std::cout << "잘못된 선택입니다. 다시 시도하세요.\n";
        }
    }

    return 0;
}