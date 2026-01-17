/**
 * @file main.cpp
 * @brief Test complet de la librairie MyButton V2.1.0.
 * @details Teste les événements : Court, Double, Long, Très Long.
 * Utilise le Pin 48 (Switch::PUSH) défini par l'utilisateur.
 * @author Charles Grenouilloux
 */

#include <Arduino.h>
#include <MyButton.h>

// =============================================================================
// 1. DÉFINITION DU PINOUT (Selon ta spécification)
// =============================================================================
namespace Switch {
constexpr uint8_t PUSH = 48;  // Le bouton principal de test
constexpr uint8_t START = 45; // (Non utilisé ici, mais présent pour info)
} // namespace Switch

// =============================================================================
// 2. INSTANCIATION
// =============================================================================
// Pin 48, Active Low (Input Pullup), Debounce par défaut (20ms)
MyButton btn(Switch::PUSH, true);

// =============================================================================
// 3. CALLBACKS (Réactions aux événements)
// =============================================================================

void onClick() {
  Serial.println("✅ [EVENT] CLICK (Appui court)");
  Serial.println(
      "   (Note : Déclenché au relâchement après le délai double-clic)");
}

void onDoubleClick() {
  Serial.println("🚀 [EVENT] DOUBLE CLICK");
  Serial.println("   (Note : Déclenché immédiatement au 2ème appui)");
}

void onLongPress() {
  Serial.println("⏳ [EVENT] LONG PRESS (> 1s)");
  Serial.println("   (Note : Déclenché pendant le maintien)");
}

void onVeryLongPress() {
  Serial.println("🛑 [EVENT] VERY LONG PRESS (> 3s)");
  Serial.println(
      "   (Note : Déclenché après le Long Press si maintenu encore)");
}

// =============================================================================
// 4. SETUP
// =============================================================================
void setup() {
  // Initialisation Série
  Serial.begin(115200);
  while (!Serial)
    delay(10);
  delay(1000);

  Serial.println("\n\n===============================================");
  Serial.println("      TEST MYBUTTON V2.1.0 (PIN 48)            ");
  Serial.println("===============================================");

  // Configuration optionnelle (pour bien sentir le double clic)
  btn.setDoubleClickWindow(300); // 300ms pour cliquer 2 fois

  // Attachement des fonctions
  btn.onShortPress(onClick);
  btn.onDoubleClick(onDoubleClick);
  btn.onLongPress(onLongPress);
  btn.onVeryLongPress(onVeryLongPress);

  Serial.println("PRÊT ! Actions possibles :");
  Serial.println(" - Appui bref");
  Serial.println(" - Double appui rapide");
  Serial.println(" - Appui maintenu (1s et 3s)");
  Serial.println("-----------------------------------------------\n");
}

// =============================================================================
// 5. LOOP
// =============================================================================
void loop() {
  // 1. MOTEUR : Mise à jour impérative
  btn.tick();

  // 2. FEEDBACK VISUEL (Polling)
  // Permet de voir la réactivité brute du bouton indépendamment des événements
  static bool wasPressed = false;
  bool isPressed = btn.isPressed();

  if (isPressed != wasPressed) {
    if (isPressed)
      Serial.print("⬇️ "); // Appui détecté
    else
      Serial.print("⬆️ "); // Relâchement détecté
    wasPressed = isPressed;
  }
}