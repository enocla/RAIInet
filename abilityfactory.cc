export module abilityfactory;
import <memory>;
import <string>;
import <vector>;

import ids;
import ability;

// the card for a letter on the command line, e.g. 'L' is Link Boost
export std::unique_ptr<Ability> makeAbility(char letter, PlayerId owner);
// one card per letter, e.g. "LFDSP", throws std::invalid_argument if invalid
export std::vector<std::unique_ptr<Ability>>
makeAbilities(const std::string &order, PlayerId owner);
