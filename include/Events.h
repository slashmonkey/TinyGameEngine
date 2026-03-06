#pragma once

enum class EventType
{
    None = 0,
    WindowClose,
    WindowResize,
    KeyPressed,
    KeyReleased,
    KeyTyped,
    MouseButtonPressed,
    MouseButtonReleased,
    MouseMoved,
    MouseScrolled
};

class Event
{
  public:
    virtual ~Event() = default;
    virtual EventType getEventType() const = 0;
    bool handled = false;
};

class EventDispatcher
{
  public:
    EventDispatcher(Event& event)
        : m_Event(event)
    {
    }

    template <typename T, typename F>
    bool dispatch(const F& func)
    {
        if (m_Event.getEventType() == T::getStaticType())
        {
            m_Event.handled |= func(static_cast<T&>(m_Event));
            return true;
        }
        return false;
    }

  private:
    Event& m_Event;
};

#define EVENT_CLASS_TYPE(type)                                                                                         \
    static EventType getStaticType()                                                                                   \
    {                                                                                                                  \
        return EventType::type;                                                                                        \
    }                                                                                                                  \
    virtual EventType getEventType() const override                                                                    \
    {                                                                                                                  \
        return getStaticType();                                                                                        \
    }

// --- Application Events ---
class WindowResizeEvent : public Event
{
  public:
    WindowResizeEvent(unsigned int width, unsigned int height)
        : m_Width(width)
        , m_Height(height)
    {
    }
    inline unsigned int getWidth() const
    {
        return m_Width;
    }
    inline unsigned int getHeight() const
    {
        return m_Height;
    }
    EVENT_CLASS_TYPE(WindowResize)
  private:
    unsigned int m_Width, m_Height;
};

class WindowCloseEvent : public Event
{
  public:
    WindowCloseEvent() = default;
    EVENT_CLASS_TYPE(WindowClose)
};

// --- Key Events ---
class KeyEvent : public Event
{
  public:
    inline int getKeyCode() const
    {
        return m_KeyCode;
    }

  protected:
    KeyEvent(int keycode)
        : m_KeyCode(keycode)
    {
    }
    int m_KeyCode;
};

class KeyPressedEvent : public KeyEvent
{
  public:
    KeyPressedEvent(int keycode, int repeatCount)
        : KeyEvent(keycode)
        , m_RepeatCount(repeatCount)
    {
    }
    inline int getRepeatCount() const
    {
        return m_RepeatCount;
    }
    EVENT_CLASS_TYPE(KeyPressed)
  private:
    int m_RepeatCount;
};

class KeyReleasedEvent : public KeyEvent
{
  public:
    KeyReleasedEvent(int keycode)
        : KeyEvent(keycode)
    {
    }
    EVENT_CLASS_TYPE(KeyReleased)
};

class KeyTypedEvent : public KeyEvent
{
  public:
    KeyTypedEvent(int keycode)
        : KeyEvent(keycode)
    {
    }
    EVENT_CLASS_TYPE(KeyTyped)
};

// --- Mouse Events ---
class MouseMovedEvent : public Event
{
  public:
    MouseMovedEvent(float x, float y)
        : m_MouseX(x)
        , m_MouseY(y)
    {
    }
    inline float getX() const
    {
        return m_MouseX;
    }
    inline float getY() const
    {
        return m_MouseY;
    }
    EVENT_CLASS_TYPE(MouseMoved)
  private:
    float m_MouseX, m_MouseY;
};

class MouseScrolledEvent : public Event
{
  public:
    MouseScrolledEvent(float xOffset, float yOffset)
        : m_XOffset(xOffset)
        , m_YOffset(yOffset)
    {
    }
    inline float getXOffset() const
    {
        return m_XOffset;
    }
    inline float getYOffset() const
    {
        return m_YOffset;
    }
    EVENT_CLASS_TYPE(MouseScrolled)
  private:
    float m_XOffset, m_YOffset;
};

class MouseButtonEvent : public Event
{
  public:
    inline int getMouseButton() const
    {
        return m_Button;
    }

  protected:
    MouseButtonEvent(int button)
        : m_Button(button)
    {
    }
    int m_Button;
};

class MouseButtonPressedEvent : public MouseButtonEvent
{
  public:
    MouseButtonPressedEvent(int button)
        : MouseButtonEvent(button)
    {
    }
    EVENT_CLASS_TYPE(MouseButtonPressed)
};

class MouseButtonReleasedEvent : public MouseButtonEvent
{
  public:
    MouseButtonReleasedEvent(int button)
        : MouseButtonEvent(button)
    {
    }
    EVENT_CLASS_TYPE(MouseButtonReleased)
};
