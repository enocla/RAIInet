module blockadeability;
import <memory>;
import board;
import piece;
import blockade;

BlockadeAbility::BlockadeAbility(PlayerId owner) : Ability{owner, "Blockade"} {}

void BlockadeAbility::apply(Board &board, Player &user, const Target &target) {
  board.placeEffect(emptySquareOnBoard(board, target),
                    std::make_unique<Blockade>());
}
