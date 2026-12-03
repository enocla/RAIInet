export module firewallability;

import <memory>;
import ids;
import board;
import player;
import ability;
import piece;
import firewall;

// places your firewall on an empty square
export class FirewallAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit FirewallAbility(PlayerId owner);
};

FirewallAbility::FirewallAbility(PlayerId owner) : Ability{owner, "Firewall"} {}

void FirewallAbility::apply(Board &board, Player &user, const Target &target) {
  board.placeEffect(emptySquareOnBoard(board, target),
                    std::make_unique<Firewall>(user.getId()));
}
