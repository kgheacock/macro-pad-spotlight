pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Layouts
import MacroLight

Text {
    Layout.fillWidth: true
    color: Theme.textMuted
    font.pointSize: Theme.smallerFontSize
    font.weight: Font.DemiBold
    elide: Text.ElideRight
}
