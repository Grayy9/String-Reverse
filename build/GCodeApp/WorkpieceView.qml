import QtQuick
import QtQuick3D

View3D {
    id: view
    property var pathData: []

    environment: SceneEnvironment { 
        clearColor: "black"
        backgroundMode: SceneEnvironment.Color 
    }

    Node {
        Repeater3D {
            model: Math.min(view.pathData.length, 15000)
            delegate: Model {
                position: modelData.workPos
                source: "#Sphere"
                scale: Qt.vector3d(0.005, 0.005, 0.005) 
                materials: [ DefaultMaterial { diffuseColor: "white" } ]
            }
        }

        Repeater3D {
            model: view.pathData
            delegate: Model {
                visible: modelData.isFacePoint && (index % 5 === 0)
                position: modelData.workPos
                source: "#Cylinder"
                scale: Qt.vector3d(0.001, 0.12, 0.001)
                rotation: modelData.rotation 
                materials: [ DefaultMaterial { diffuseColor: "white" } ]
            }
        }
    }
}