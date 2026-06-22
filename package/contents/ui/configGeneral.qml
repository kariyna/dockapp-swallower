import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Kirigami.FormLayout {
    id: page
    
    // The "cfg_" prefix magically ties this text box to the XML variable
    property alias cfg_windowClass: classField.text
    
    TextField {
        id: classField
        Kirigami.FormData.label: "Dockapp Window Class:"
        placeholderText: "e.g., wmnd, wmclock"
    }
}
