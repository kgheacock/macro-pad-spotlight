#pragma once
#include <QtQml/qqmlregistration.h>
#include <QObject>
#include <QTimer>
#include <functional>

namespace macrolight::permissions {

enum class MicrophoneStatus { NotDetermined, Granted, Denied };

MicrophoneStatus microphoneStatus();
// Shows the system prompt. The callback runs on the main thread once the user answered.
void requestMicrophone(std::function<void(bool granted)> done);
void openMicrophoneSettings();

} // namespace macrolight::permissions

class MacosPermissionService : public QObject {
  Q_OBJECT
  QML_ANONYMOUS
  Q_PROPERTY(bool accessibilityGranted READ accessibilityGranted NOTIFY accessibilityGrantedChanged)
  Q_PROPERTY(bool fullDiskAccessGranted READ fullDiskAccessGranted NOTIFY fullDiskAccessGrantedChanged)
  Q_PROPERTY(bool supported READ supported CONSTANT)

signals:
  void accessibilityGrantedChanged();
  void fullDiskAccessGrantedChanged();

public:
  explicit MacosPermissionService(QObject *parent = nullptr);

  bool accessibilityGranted() const { return m_accessibilityGranted; }
  bool fullDiskAccessGranted() const { return m_fullDiskAccessGranted; }
  bool supported() const;

  void setWatching(bool value);

  Q_INVOKABLE void requestAccessibility();
  Q_INVOKABLE void requestFullDiskAccess();

private:
  void refresh();

  QTimer m_pollTimer;
  bool m_accessibilityGranted = false;
  bool m_fullDiskAccessGranted = false;
};
