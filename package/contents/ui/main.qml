import QtQuick
import QtQuick.Layouts
import org.kde.plasma.plasmoid
import org.retro.dockappswallower 1.0

PlasmoidItem {
    id: root
    preferredRepresentation: fullRepresentation
    
    Layout.minimumWidth: 60
    Layout.minimumHeight: 60

    fullRepresentation: Item {
        width: 60
        height: 60
        
        // The helper box is still here, but you'll rarely see it now
        Rectangle {
            anchors.fill: parent
            color: "magenta"
            opacity: 0.3 
            visible: !container.window
        }
        
        WindowSwallower {
            id: swallower
            windowClass: Plasmoid.configuration.windowClass 
        }

        WindowContainer {
            id: container
            anchors.fill: parent
            window: swallower.embeddedWindow
        }

        // The Automation Engine
        Timer {
            id: autoSwallowTimer
            interval: 1000 // Fires every 1000ms (1 second)
            running: !container.window // Only runs if the window is NOT swallowed yet
            repeat: true
            onTriggered: {
                swallower.embed()
            }
        }

        // Keep the click fallback just in case
        MouseArea {
            anchors.fill: parent
            onClicked: swallower.embed()
        }
    }
}
