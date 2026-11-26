
class OpenTextBoxEvent : public Event {
public:

    int pressed_key_;

    OpenTextBoxEvent(int pressed_key) : pressed_key_(pressed_key) {}
};
