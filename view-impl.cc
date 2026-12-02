module view;

import <string>;
import <vector>;
import piece;
import player;
import board;
import ability;

const int LINKS_PER_LINE = 4;

View::View(const Game &game, std::optional<PlayerId> viewpoint)
    : game{game}, viewpoint{viewpoint} {}

View::~View() {}

void View::notify(Event e) {
  if (e == Event::Changed) {
    render();
  } else if (e == Event::ShowAbilities) {
    showAbilities();
  }
}

std::vector<std::string> View::playerLines(PlayerId player,
                                           PlayerId viewer) const {
  const Player &p = game.player(player);
  int abilitiesLeft = 0;
  for (const auto &card : game.abilities.at(player.value - 1)) {
    if (!card->isUsed())
      ++abilitiesLeft;
  }

  std::vector<std::string> lines{
      "Player " + std::to_string(player.value) + ":",
      "Downloaded: " + std::to_string(p.getDownloadedData()) + "D, " +
          std::to_string(p.getDownloadedViruses()) + "V",
      "Abilities: " + std::to_string(abilitiesLeft)};

  // links "a: V1 b: D4 c: ? d: V2"
  std::string line;
  for (int i = 0; i < LINKS_PER_PLAYER; ++i) {
    if (i % LINKS_PER_LINE != 0)
      line += ' '; // space btw entries except for line start/end
    int linkId = (player.value - 1) * LINKS_PER_PLAYER + i;
    const Piece &piece = game.board.getPiece(PieceId{linkId});
    line += piece.symbol();
    line += ": ";
    if (piece.isVisibleTo(viewer)) {
      line += piece.getType() == PieceType::Data ? 'D' : 'V';
      line += std::to_string(piece.getStrength());
    } else {
      line += '?';
    }
    if (i % LINKS_PER_LINE == LINKS_PER_LINE - 1) {
      lines.push_back(line); // new line after 4th and 8th link
      line.clear();
    }
  }
  return lines;
}

std::vector<std::string> View::abilityLines(PlayerId player) const {
  std::vector<std::string> lines;
  const auto &cards = game.abilities.at(player.value - 1);
  for (std::size_t i = 0; i < cards.size(); ++i) {
    lines.push_back(std::to_string(i + 1) + ": " + cards[i]->getName() +
                    (cards[i]->isUsed() ? " (used)" : " (unused)"));
  }
  return lines;
}
