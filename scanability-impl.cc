module scanability;
import board;
import piece;

ScanAbility::ScanAbility(PlayerId owner) : Ability{owner, "Scan"} {}

void ScanAbility::apply(Board &board, Player &user, const Target &target) {
  // scanning does not reveal player's own links (just reject)
  opponentLink(board, target).revealTo(user.getId());
}
