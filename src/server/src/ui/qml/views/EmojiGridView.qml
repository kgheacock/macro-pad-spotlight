pragma ComponentBehavior: Bound
import QtQuick
import MacroLight

GenericGridView {
    columns: 8

    cellDelegate: Component {
        Item {
            id: cellRoot
            readonly property GridCell host: parent as GridCell

            ViciImage {
                anchors.fill: parent
                source: cellRoot.host?.cell?.icon ?? ""
                fillMode: Image.PreserveAspectFit
                sourceSize: Qt.size(64, 64)
            }
        }
    }
}
