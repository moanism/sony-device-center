#pragma once

#include <QObject>
#include <QString>

namespace sony::devicecenter {

// A system-wide keyboard shortcut that works while another app has focus.
// Implemented on Windows with RegisterHotKey and a message-only window;
// elsewhere it never registers and isRegistered() is false.
class GlobalHotkey : public QObject {
    Q_OBJECT
public:
    // Ctrl+Alt+Q by default.
    explicit GlobalHotkey(QObject* parent = nullptr);
    ~GlobalHotkey() override;

    [[nodiscard]] bool isRegistered() const { return _registered; }
    // Human-readable shortcut, e.g. "Ctrl+Alt+Q"; empty when not registered.
    [[nodiscard]] QString label() const { return _registered ? _label : QString(); }

    // Called from the native window procedure; not part of the public API.
    void notifyActivated() { emit activated(); }

signals:
    void activated();

private:
    bool _registered{false};
    QString _label{QStringLiteral("Ctrl+Alt+Q")};
    void* _window{nullptr};
};

} // namespace sony::devicecenter
