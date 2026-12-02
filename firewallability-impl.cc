module firewallability;
import <memory>;
import board;
import piece;
import firewall;

FirewallAbility::FirewallAbility(PlayerId owner) : Ability{owner, "Firewall"} {}

void FirewallAbility::apply(Board &board, Player &user, const Target &target) {
  board.placeEffect(emptySquareOnBoard(board, target),
                    std::make_unique<Firewall>(user.getId()));
}
