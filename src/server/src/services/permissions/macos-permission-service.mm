#include "macos-permission-service.hpp"
#import <AppKit/AppKit.h>
#import <AVFoundation/AVFoundation.h>
#include <ApplicationServices/ApplicationServices.h>
#include <fcntl.h>
#include <unistd.h>
#include <QPointer>

namespace {

constexpr int POLL_INTERVAL_MS = 1000;

constexpr const char *ACCESSIBILITY_PANE_URL =
    "x-apple.systempreferences:com.apple.preference.security?Privacy_Accessibility";

constexpr const char *FULL_DISK_PANE_URL =
    "x-apple.systempreferences:com.apple.preference.security?Privacy_AllFiles";

constexpr const char *MICROPHONE_PANE_URL =
    "x-apple.systempreferences:com.apple.preference.security?Privacy_Microphone";

// FDA has no query API; readability of a TCC-protected file is the standard probe
bool probeFullDiskAccess() {
  NSArray<NSString *> *probes = @[
    [@"~/Library/Application Support/com.apple.TCC/TCC.db" stringByExpandingTildeInPath],
    @"/Library/Application Support/com.apple.TCC/TCC.db",
  ];

  for (NSString *path in probes) {
    int fd = open(path.fileSystemRepresentation, O_RDONLY);
    if (fd >= 0) {
      close(fd);
      return true;
    }
  }

  return false;
}

void openPane(const char *url) { [NSWorkspace.sharedWorkspace openURL:[NSURL URLWithString:@(url)]]; }

} // namespace

namespace macrolight::permissions {

MicrophoneStatus microphoneStatus() {
  switch ([AVCaptureDevice authorizationStatusForMediaType:AVMediaTypeAudio]) {
  case AVAuthorizationStatusAuthorized:
    return MicrophoneStatus::Granted;
  case AVAuthorizationStatusNotDetermined:
    return MicrophoneStatus::NotDetermined;
  case AVAuthorizationStatusDenied:
  case AVAuthorizationStatusRestricted:
    return MicrophoneStatus::Denied;
  }
  return MicrophoneStatus::Denied;
}

void requestMicrophone(std::function<void(bool)> done) {
  auto shared = std::make_shared<std::function<void(bool)>>(std::move(done));
  [AVCaptureDevice requestAccessForMediaType:AVMediaTypeAudio
                           completionHandler:^(BOOL granted) {
                             dispatch_async(dispatch_get_main_queue(), ^{ (*shared)(granted); });
                           }];
}

void openMicrophoneSettings() { openPane(MICROPHONE_PANE_URL); }

} // namespace macrolight::permissions

MacosPermissionService::MacosPermissionService(QObject *parent) : QObject(parent) {
  m_accessibilityGranted = AXIsProcessTrusted();
  m_fullDiskAccessGranted = probeFullDiskAccess();
  m_pollTimer.setInterval(POLL_INTERVAL_MS);
  connect(&m_pollTimer, &QTimer::timeout, this, &MacosPermissionService::refresh);
}

bool MacosPermissionService::supported() const { return true; }

void MacosPermissionService::setWatching(bool value) {
  if (value == m_pollTimer.isActive()) return;
  if (value) {
    refresh();
    m_pollTimer.start();
  } else {
    m_pollTimer.stop();
  }
}

void MacosPermissionService::requestAccessibility() {
  const void *keys[] = {kAXTrustedCheckOptionPrompt};
  const void *values[] = {kCFBooleanTrue};
  CFDictionaryRef options = CFDictionaryCreate(
      kCFAllocatorDefault, keys, values, 1, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
  AXIsProcessTrustedWithOptions(options);
  CFRelease(options);

  openPane(ACCESSIBILITY_PANE_URL);
  refresh();
}

void MacosPermissionService::requestFullDiskAccess() { openPane(FULL_DISK_PANE_URL); }

void MacosPermissionService::refresh() {
  const bool accessibility = AXIsProcessTrusted();
  if (accessibility != m_accessibilityGranted) {
    m_accessibilityGranted = accessibility;
    emit accessibilityGrantedChanged();
  }

  const bool fullDisk = probeFullDiskAccess();
  if (fullDisk != m_fullDiskAccessGranted) {
    m_fullDiskAccessGranted = fullDisk;
    emit fullDiskAccessGrantedChanged();
  }
}
