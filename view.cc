export module view;

import <optional>;
import <string>;
import <vector>;
import observer;
import ids;
import game;

export class View : public Observer {
protected:
  const Game & game;
  std::optional<PlayerId> viewpoint;

  std::vector<std::string> playerLines(PlayerId player, PlayerId viewer) const;
  std::vector<std::string> abilityLines(PlayerId player) const;

public:
  explicit View(const Game &game, std::optional<PlayerId> viewpoint = std::nullopt);
  ~View() override;
  void notify(Event e) override;
  virtual void render() = 0;
  virtual void showAbilities() {}
};
