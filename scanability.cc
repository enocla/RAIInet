export module scanability;

import ids;
import board;
import player;
import ability;
import piece;

// reveals one of the opponent's links to you
export class ScanAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit ScanAbility(PlayerId owner);
};

ScanAbility::ScanAbility(PlayerId owner) : Ability{owner, "Scan"} {}

void ScanAbility::apply(Board &board, Player &user, const Target &target) {
  // scanning does not reveal player's own links (just reject)
  opponentLink(board, target).revealTo(user.getId());
}
