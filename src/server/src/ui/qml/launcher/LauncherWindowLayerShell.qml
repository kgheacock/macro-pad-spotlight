pragma ComponentBehavior: Bound
import org.kde.layershell as LayerShell
import MacroLight

LauncherWindow {
    shadowPadding: WindowMaterial.supportsRegionalBlur ? Config.shadowSize : 0

    LayerShell.Window.anchors: LayerShell.Window.AnchorNone
    LayerShell.Window.scope: "macrolight"
    LayerShell.Window.wantsToBeOnActiveScreen: true
    LayerShell.Window.layer: Launcher.lsLayer
    LayerShell.Window.keyboardInteractivity: Launcher.lsKeyboardInteractivity
}
