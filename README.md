# UE5 Tactical Shooter Systems Prototype

A technical demonstration of a third-person shooter framework in Unreal Engine 5. This project focuses on the interplay between infantry combat, vehicle-based engagement, and systemic AI logic.

## 🚀 Key Features

### 🔫 Tactical Combat & AI
*   **Objective-Based Logic:** Integrated a win-state condition requiring the elimination of 5 specific NPC targets.
*   **Dynamic AI Response:** Implemented a "Police" faction that utilizes search-and-destroy logic to track and engage the player.
*   **Movement Mechanics:** Custom third-person movement featuring sprinting (Shift) and refined ADS (Aim Down Sights) functionality.

### 🚗 Vehicle Systems
*   **Chaos Physics:** Fully drivable vehicle with customized handling and physics.
*   **Damage & Destruction:** Implemented a damage system for vehicles, including "Blast" logic and mesh state changes upon destruction.

### 🧪 Visual Effects (Niagara)
*   **Material-Driven Dissolve:** Custom Niagara particle system that replaces character meshes with a "Neon Green" disintegration effect upon death.
*   **Systemic VFX:** Optimized particle triggers linked to actor health states.

### 💻 User Interface & Optimization
*   **Dynamic Scalability:** A functional pause menu (P) allowing real-time switching between Low, Medium, High, and Epic scalability settings.
*   **Game State Management:** Implemented Resume, Restart, and Quit functionality with clean session handling.
*   **Real-time HUD:** Dynamic health bars for both the player and the AI threat.

## 🛠️ Technical Details
*   **Engine Version:** Unreal Engine 5.x
*   **Primary Scripting:** C++ (Core gameplay systems, AI controllers, and damage logic)
*   **Secondary Scripting:** Blueprints (UI implementation and VFX triggering)
*   **Physics:** Chaos Physics Engine for vehicle dynamics and destruction.
*   **VFX:** Niagara System for custom disintegration effects.

## 🎮 How to Play

### ⌨️ Controls

| Action | Key |
| :--- | :--- |
| **Movement** | `W`, `A`, `S`, `D` |
| **Sprint** | `Left Shift` (Hold) |
| **Aim Down Sights** | `Right Click` (Hold) |
| **Shoot / Fire** | `Left Click` |
| **Enter/Drive Vehicle** | `F` (Interact) |
| **Pause / Menu** | `P` |

### 🎯 Objective
*   **The Hunt:** You must find and eliminate **5 NPC targets** to secure a victory.
*   **The Threat:** Local Police forces are on high alert. If they neutralize you before you complete your objective, the mission is lost.
*   **Quality Settings:** Press `P` at any time to adjust the visual quality (Low to Epic) or restart the session.


## 📸 Project Goals
This project was built as a vertical slice to master:
1. Cross-system communication (Vehicle to Character).
2. UI/UX performance optimization.
3. Event-driven programming for win/loss conditions.
