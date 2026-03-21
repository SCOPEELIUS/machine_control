import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts
import QtQuick.Effects

// import QtQuick.Controls
import QtQuick.Controls 2.15
import io.vortan.weather 1.0

Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Weather")
    minimumHeight: 500
    minimumWidth: 500
    color: "pink"

    Weather {
        id: weather
    }

    Image {
        id: backgroundimage
        anchors.fill: parent
        source: "qrc:/Images/bg3.jpg"
        fillMode: Image.PreserveAspectCrop
    }
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {

            GradientStop {
                position: 0.0
                color: Qt.rgba(0, 0, 0, 0.9)
            }
            GradientStop {
                position: 0.4
                color: Qt.rgba(0, 0, 0, 0.8)
            }
            GradientStop {
                position: 1.0
                color: Qt.rgba(0, 0, 0, 0.0)
            }
        }

        MouseArea {
            anchors.fill: parent
            onClicked: {
                // Steals the focus away from the SearchField
                forceActiveFocus();
            }
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 35
            spacing: 20
            Rectangle {
                id: rectangle1
                opacity: 1
                visible: true
                color: "#00fffbfa"
                border.color: "#00ffffff"
                Layout.alignment: Qt.AlignHCenter
                Layout.fillWidth: true
                Layout.preferredHeight: parent.height * 0.1
                Layout.maximumHeight: 50

                TextField {
                    id: searchField
                    placeholderText: "Search city..." // Adds nice helper text
                    color: "#ffffff"

                    anchors.centerIn: parent
                    width: parent.width
                    height: parent.height

                    Layout.alignment: Qt.AlignHCenter
                    Material.theme: Material.Dark
                    Material.accent: "#ffffffff"

                    background: Rectangle {
                        color: "#40000000" // 25% transparent black
                        radius: searchField.height / 2
                        border.color: "#60ffffff"
                        border.width: 0
                    }
                    leftPadding: 40
                    rightPadding: 40

                    // 1. The Typing Signal
                    onTextEdited: {
                        weather.fetchSuggestions(text);
                        // Open the dropdown if we typed enough letters
                        if (text.length >= 2) {
                            suggestionPopup.open();
                        } else {
                            suggestionPopup.close();
                        }
                    }

                    // 2. The Enter Key Signal
                    onAccepted: {
                        weather.searchCity(text);
                        searchField.text = "";
                        weather.fetchSuggestions(""); // Tells C++ to clear the model
                        suggestionPopup.close();
                        forceActiveFocus();  // Drop the keyboard cursor
                    }

                    // 3. The Custom Dropdown Menu
                    Popup {
                        id: suggestionPopup
                        y: searchField.height + 5 // Float just below the search bar
                        width: searchField.width
                        padding: 0

                        // Close if the user clicks somewhere else
                        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

                        background: Rectangle {
                            color: "#aa000000" // Dark semi-transparent background
                            radius: 10
                        }

                        contentItem: ListView {
                            id: listView
                            // Automatically grow, but stop at 200px tall so it doesn't cover the whole screen
                            implicitHeight: Math.min(contentHeight, 200)
                            clip: true

                            // Point directly to your C++ model!
                            model: weather.suggestions

                            delegate: ItemDelegate {
                                width: listView.width
                                text: model.display

                                contentItem: Text {
                                    text: parent.text
                                    color: parent.hovered ? "#ffffff" : "#cccccc"
                                    font.pointSize: 12
                                    verticalAlignment: Text.AlignVCenter
                                }

                                // 4. The Click Signal (Replaces onActivated)
                                onClicked: {
                                    weather.searchSelectedCity(index);
                                    searchField.text = "";
                                    weather.fetchSuggestions(""); // Tells C++ to clear the model
                                    suggestionPopup.close();
                                    forceActiveFocus();
                                }
                            }
                        }
                    }
                }
            }

            Rectangle {
                id: rectangle
                opacity: 1
                color: "#00ffffff"
                // Title section
                Layout.alignment: Qt.AlignHCenter
                Layout.fillWidth: true
                Layout.preferredHeight: parent.height * 0.3

                Label {
                    id: label
                    width: 371
                    height: 63
                    visible: true
                    color: "#ffffff"
                    text: weather.temperature
                    anchors.top: parent.top
                    anchors.topMargin: -1
                    font.letterSpacing: 2.1
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    wrapMode: Text.WordWrap
                    font.family: "Verdana"
                    anchors.horizontalCenterOffset: 0
                    font.styleName: "Bold"
                    anchors.horizontalCenter: parent.horizontalCenter
                    font.pointSize: 28
                }

                Label {
                    id: label1
                    y: 55
                    width: 331
                    height: 44
                    color: "#ffffff"
                    text: weather.cityName
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    wrapMode: Text.WordWrap
                    font.family: "Verdana"
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.horizontalCenterOffset: 0
                    font.pointSize: 18
                    font.styleName: "Regular"
                }

                Label {
                    id: label2
                    width: 570
                    height: 34
                    color: "#d1cfcf"
                    text: "Today expect a rainy day with temperature reaching" + weather.temperature
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 0
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    wrapMode: Text.WordWrap
                    font.family: "Verdana"
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }
            GridLayout {
                columns: 2
                columnSpacing: 35
                rowSpacing: 25
                Layout.topMargin: 10

                Pane {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    background: Rectangle {
                        color: "#60000000"
                        anchors.fill: parent
                        radius: 15
                    }
                    ColumnLayout {
                        Label {
                            text: "Feels like"
                            color: "#d1cfcf"
                            font.family: "Verdana"
                        }
                        Label {
                            text: weather.temperature
                            color: "#ffffff"
                            font.family: "Verdana"
                            font.bold: true
                            font.pointSize: 16
                        }
                        Item {
                            Layout.fillHeight: true
                        }
                        Label {
                            text: "Humidity is making it feel better"
                            color: "#d1cfcf"
                            font.family: "Verdana"
                            font.pointSize: 8
                        }
                    }
                }

                Pane {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    background: Rectangle {
                        color: "#60000000"
                        anchors.fill: parent
                        radius: 15
                    }
                    ColumnLayout {
                        Label {
                            text: "Precipitation"
                            color: "#d1cfcf"
                            font.family: "Verdana"
                        }
                        Label {
                            text: weather.rain
                            color: "#ffffff"
                            font.family: "Verdana"
                            font.bold: true
                            font.pointSize: 16
                        }
                        Item {
                            Layout.fillHeight: true
                        }
                        Label {
                            text: "Humidity is making it feel better"
                            color: "#d1cfcf"
                            font.family: "Verdana"
                            font.pointSize: 8
                        }
                    }
                }

                Pane {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    background: Rectangle {
                        color: "#60000000"
                        anchors.fill: parent
                        radius: 15
                    }
                    ColumnLayout {
                        Label {
                            text: "Humidity"
                            color: "#d1cfcf"
                            font.family: "Verdana"
                        }
                        Item {
                            Layout.fillHeight: true
                        }
                        Label {
                            text: weather.humidity
                            color: "#ffffff"
                            font.family: "Verdana"
                            font.bold: true
                            font.pointSize: 16
                        }
                    }
                }

                Pane {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    background: Rectangle {
                        color: "#60000000"
                        anchors.fill: parent
                        radius: 15
                    }
                    ColumnLayout {

                        Label {
                            text: "Wind speed"
                            color: "#d1cfcf"
                            font.family: "Verdana"
                        }
                        Item {
                            Layout.fillHeight: true
                        }
                        Label {
                            text: weather.windSpeed
                            color: "#ffffff"
                            font.family: "Verdana"
                            font.bold: true
                            font.pointSize: 16
                        }
                    }
                }
            }
        }
    }
}
