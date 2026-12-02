module game;
import <string>;
import <stdexcept>;

Game::Game(GameSetup setup)
    : board{std::move(setup.links)}, abilities{std::move(setup.abilities)} {
  for (int p = 1; p <= PLAYER_COUNT; ++p)
    players.emplace_back(PlayerId{p});
}

const Board &Game::getBoard() const { return board; }
PlayerId Game::getCurrentPlayer() const { return currentPlayer; }
std::optional<PlayerId> Game::getWinner() const { return winner; }

// player ids are 1-indexed
Player &Game::player(PlayerId id) { return players.at(id.value - 1); }
const Player &Game::player(PlayerId id) const {
  return players.at(id.value - 1);
}

const std::vector<std::unique_ptr<Ability>> &
Game::cardsOf(PlayerId id) const {
  return abilities.at(id.value - 1);
}

int Game::abilitiesLeft(PlayerId id) const {
  int left = 0;
  for (const auto &card : cardsOf(id)) {
    if (!card->isUsed())
      ++left;
  }
  return left;
}

void Game::download(PieceId pieceId, PlayerId recipient) {
  player(recipient).recordDownload(board.removeFromBoard(pieceId, recipient));
}

bool Game::handleBattle(Piece &opponent, Piece &challenger) {
  opponent.revealTo(challenger.getOwner());
  challenger.revealTo(opponent.getOwner());

  if (opponent.getStrength() > challenger.getStrength()) {
    // Opponent wins
    download(challenger.getId(), opponent.getOwner());
    return false;
  } else {
    // You win (you're stronger or tie)
    download(opponent.getId(), challenger.getOwner());
    return true;
  }
}

void Game::move(PieceId pieceId, Direction dir) {
  if (isOver())
    throw std::invalid_argument{"the game is over"};

  std::string link = std::string{"link "} + pieceId.symbol();
  auto optionalpos = board.findPiece(pieceId);

  if (!optionalpos.has_value())
    throw std::invalid_argument{link + " has already been downloaded"};

  auto pos = optionalpos.value();
  auto &piece = board.getPiece(pieceId);

  if (piece.getOwner() != currentPlayer)
    throw std::invalid_argument{link + " isn't yours"};

  auto step = piece.moveFor(dir);
  if (!step.has_value())
    throw std::invalid_argument{link + " can't move in that direction"};
  auto next = Position{pos.row + step->dy, pos.col + step->dx};

  if (!board.contains(next)) {
    // off an opponent's edge downloads it for the mover
    auto edge = board.edgeOwner(next);
    if (!edge.has_value() || edge == piece.getOwner())
      throw std::invalid_argument{link + " can't move off that edge"};
    download(piece.getId(), piece.getOwner());
    endTurn();
    return;
  }

  auto &nextsquare = board.at(next);

  if (nextsquare.effect && nextsquare.effect->blocking(piece))
    throw std::invalid_argument{link + " can't move onto that square"};

  // Both pieces of the same player
  if (nextsquare.occupant.has_value() &&
      board.getPiece(nextsquare.occupant.value()).getOwner() ==
          piece.getOwner())
    throw std::invalid_argument{link + " can't move onto your own link"};

  enter(piece, next);
  endTurn();
}

void Game::useAbility(int n, Target target) {
  if (isOver())
    throw std::invalid_argument{"the game is over"};
  if (abilityUsedThisTurn)
    throw std::invalid_argument{"already used an ability this turn"};

  auto &cards = abilities.at(currentPlayer.value - 1);
  if (n < 1 || n > (int)cards.size())
    throw std::invalid_argument{"no ability " + std::to_string(n)};
  cards[n - 1]->use(board, player(currentPlayer), target);

  abilityUsedThisTurn = true;
  checkWin();
  notifyObservers();
}

void Game::enter(Piece &piece, Position next) {
  auto &nextsquare = board.at(next);

  // squareEffect is called
  if (nextsquare.effect) {
    if (auto enterResult = nextsquare.effect->onEnter(piece);
        enterResult.has_value()) {
      download(piece.getId(), enterResult.value());
      return; // Nothing can happen after if something is downloaded
    }
  }

  if (nextsquare.occupant.has_value()) {
    auto &opponent = board.getPiece(nextsquare.occupant.value());
    // Battle
    if (!handleBattle(opponent, piece))
      return;
  }

  board.relocate(piece.getId(), next);
}

void Game::endTurn() {
  checkWin();
  currentPlayer = PlayerId{currentPlayer.value % PLAYER_COUNT + 1};
  abilityUsedThisTurn = false;
  notifyObservers();
}

void Game::checkWin() {
  for (auto &p : players) {
    if (p.getDownloadedData() >= 4) {
      winner = p.getId();
      return;
    }
  }
  auto pred = [](const Player &p) { return p.getDownloadedViruses() < 4; };

  auto it = std::ranges::find_if(players, pred);

  if (it != players.end() && std::ranges::find_if(std::next(it), players.end(),
                                                  pred) == players.end()) {
    winner = it->getId();
  }
}

bool Game::isOver() const { return winner.has_value(); }
