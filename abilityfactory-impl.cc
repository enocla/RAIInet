module abilityfactory;
import <memory>;
import <algorithm>;
import <stdexcept>;
import linkboost;
import firewallability;
import downloadability;
import polarizeability;
import scanability;
import blockadeability;
import diagonalability;
import swapability;

std::unique_ptr<Ability> makeAbility(char letter, PlayerId owner) {
  switch (letter) {
  case 'L':
    return std::make_unique<LinkBoost>(owner);
  case 'F':
    return std::make_unique<FirewallAbility>(owner);
  case 'D':
    return std::make_unique<DownloadAbility>(owner);
  case 'S':
    return std::make_unique<ScanAbility>(owner);
  case 'P':
    return std::make_unique<PolarizeAbility>(owner);
  case 'B':
    return std::make_unique<BlockadeAbility>(owner);
  case 'A':
    return std::make_unique<DiagonalAbility>(owner);
  case 'E':
    return std::make_unique<SwapAbility>(owner);
  }
  throw std::invalid_argument{std::string{"unknown ability "} + letter};
}

std::vector<std::unique_ptr<Ability>> makeAbilities(const std::string &order,
                                                    PlayerId owner) {
  if (order.size() != 5)
    throw std::invalid_argument{"need exactly 5 abilities"};

  std::vector<std::unique_ptr<Ability>> abilities;
  for (char c : order) {
    if (std::ranges::count(order, c) > 2)
      throw std::invalid_argument{std::string{"at most 2 of "} + c};
    abilities.push_back(makeAbility(c, owner));
  }
  return abilities;
}
