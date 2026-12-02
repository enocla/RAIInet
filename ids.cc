export module ids;

import <compare>;
import <optional>;

export const int LINKS_PER_PLAYER = 8;
export const int PLAYER_COUNT = 2;

// first link letter of each player, player p's is FIRST_SYMBOLS[p - 1]
const char FIRST_SYMBOLS[PLAYER_COUNT] = {'a', 'A'};

export class PlayerId {
public:
  int value; // 1-indexed, player 1 is PlayerId{1}
  auto operator<=>(const PlayerId &) const = default;
};

export class PieceId {
public:
  int value; // 0-indexed, player p's links are (p-1)*8 to (p-1)*8+7
  auto operator<=>(const PieceId &) const = default;

  // the index-th link (0 to 7) of owner
  static PieceId of(PlayerId owner, int index) {
    return PieceId{(owner.value - 1) * LINKS_PER_PLAYER + index};
  }
  PlayerId owner() const { return PlayerId{value / LINKS_PER_PLAYER + 1}; }
  int index() const { return value % LINKS_PER_PLAYER; }

  // piece letter: a-h for player 1 and A-H for player 2
  char symbol() const { return FIRST_SYMBOLS[owner().value - 1] + index(); }

  static std::optional<PieceId> fromSymbol(char c) {
    for (int p = 1; p <= PLAYER_COUNT; ++p) {
      char first = FIRST_SYMBOLS[p - 1];
      if (c >= first && c < first + LINKS_PER_PLAYER)
        return of(PlayerId{p}, c - first);
    }
    return std::nullopt;
  }
};
