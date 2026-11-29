export module observer;
import <vector>;

export enum class Event { Changed, ShowAbilities };

export class Observer {
public:
  virtual void notify(Event e) = 0;
  virtual ~Observer();
};

export class Subject {
  std::vector<Observer *> observers;

public:
  Subject();
  void attach(Observer *o);
  void detach(Observer *o);
  void notifyObservers(Event e = Event::Changed);
  virtual ~Subject() = 0;
};
