export module player;

export import ids;
import piece;

export class Player {
  PlayerId id;
  int downloadedData = 0;
  int downloadedViruses = 0;

public:
  explicit Player(PlayerId id);
  PlayerId getId() const;
  int getDownloadedData() const;
  int getDownloadedViruses() const;
  void recordDownload(PieceType type);
};
