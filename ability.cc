export module ability;
import <memory>;
import <string>;
import <vector>;

import board;
import player;
import target;

export class Ability {
  bool used = false;
  std::string name;  // name for abilities display
  // what each card actually does, called from use()
  virtual bool apply(Board &, Player &user, const Target &) = 0;

public:
  PlayerId owner;
  explicit Ability(PlayerId owner, std::string name);
  virtual ~Ability() = default;

  // returns false if the card is already used or apply() fails
  // marks the card used on success
  // we are using NVI
  bool use(Board &, Player &user, const Target &);
  bool isUsed() const;
  const std::string &getName() const;
};

export std::unique_ptr<Ability> makeAbility(char letter, PlayerId owner);
export std::vector<std::unique_ptr<Ability>>
makeAbilities(const std::string &order, PlayerId owner);

export class LinkBoost : public Ability {
  bool apply(Board &, Player &user, const Target &) override;

public:
  explicit LinkBoost(PlayerId owner);
};

export class FirewallAbility : public Ability {
  bool apply(Board &, Player &user, const Target &) override;

public:
  explicit FirewallAbility(PlayerId owner);
};

export class DownloadAbility : public Ability {
  bool apply(Board &, Player &user, const Target &) override;

public:
  explicit DownloadAbility(PlayerId owner);
};

export class PolarizeAbility : public Ability {
  bool apply(Board &, Player &user, const Target &) override;

public:
  explicit PolarizeAbility(PlayerId owner);
};

export class ScanAbility : public Ability {
  bool apply(Board &, Player &user, const Target &) override;

public:
  explicit ScanAbility(PlayerId owner);
};

export class BlockadeAbility : public Ability {
  bool apply(Board &, Player &user, const Target &) override;

public:
  explicit BlockadeAbility(PlayerId owner);
};

export class DiagonalAbility : public Ability {
  bool apply(Board &, Player &user, const Target &) override;

public:
  explicit DiagonalAbility(PlayerId owner);
};

// swaps one of your links with a random other link on the board
export class SwapAbility : public Ability {
  bool apply(Board &, Player &user, const Target &) override;

public:
  explicit SwapAbility(PlayerId owner);
};
