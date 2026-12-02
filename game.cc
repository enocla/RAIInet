export module game;

import <vector>;
import <memory>;
import <optional>;
import observer;
import player;
import piece;
import board;
import ability;

export struct GameSetup {
  std::vector<Piece> links; // every player's links
  // one entry per player, player p's at index p - 1
  std::vector<std::vector<std::unique_ptr<Ability>>> abilities;
};

export class Game : public Subject {
  std::vector<Player> players;
  Board board;
  PlayerId currentPlayer{1};
  bool abilityUsedThisTurn = false;
  std::optional<PlayerId> winner;
  // player p's cards are abilities[p - 1], card n is abilities[p - 1][n - 1]
  std::vector<std::vector<std::unique_ptr<Ability>>> abilities;

public:
  Game(GameSetup setup);

  // read only, for displays
  const Board &getBoard() const;
  const Player &player(PlayerId) const; // look up an existing player by id, ids start at 1
  PlayerId getCurrentPlayer() const;
  std::optional<PlayerId> getWinner() const;
  bool isOver() const;
  const std::vector<std::unique_ptr<Ability>> &cardsOf(PlayerId) const;
  int abilitiesLeft(PlayerId) const;

  // 1. check that it can move there (off the edge, if so, download for mover)
  // 2. check that it can move there with blocking()
  // 3. run SquareEffect::onEnter
  // 4. Handle battle
  // if the move is legal it's applied, then the turn ends
  // if not a legal move, throws std::invalid_argument saying why, changing
  // nothing, e.g.:
  //  - if the link isn't the current player's
  //  - is already downloaded
  //  - would leave the map, etc
  void move(PieceId pieceId, Direction dir);

  // The int is the card's slot number, starting at 1
  // throws std::invalid_argument saying why if the card can't be played
  void useAbility(int, Target);

private:
  Player &player(PlayerId);
  void download(PieceId pieceId, PlayerId recipient);

  bool handleBattle(Piece &opponent, Piece &challenger);
  void enter(Piece &piece, Position next);
  // should be called after every ability and move
  void checkWin();
  void endTurn();
};
