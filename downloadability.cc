export module downloadability;

import ids;
import board;
import player;
import ability;

// downloads one of the opponent's links
export class DownloadAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit DownloadAbility(PlayerId owner);
};
