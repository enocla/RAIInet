export module firewallability;

import ids;
import board;
import player;
import ability;

// places your firewall on an empty square
export class FirewallAbility : public Ability {
  void apply(Board &, Player &user, const Target &) override;

public:
  explicit FirewallAbility(PlayerId owner);
};
