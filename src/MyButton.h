/**
 * @file MyButton.h
 * @brief Gestionnaire de bouton poussoir événementiel (Debounce, LongPress,
 * DoubleClick).
 * @author Charles Grenouilloux
 * @copyright MIT
 *
 * @details
 * Permet de gérer un bouton physique avec filtrage anti-rebond et détection
 * d'événements complexes (Appui court, long, très long, double clic).
 */

#pragma once

#include <Arduino.h>
#include <inttypes.h>

/**
 * @class MyButton
 * @brief Classe principale de gestion du bouton.
 */
class MyButton {
public:
  /// Type pour les pointeurs de fonction (Callbacks)
  using ButtonCallback = void (*)();

  // -------------------------------------------------------------------------
  // Constantes par défaut (Accessibles et modifiables via setters)
  // -------------------------------------------------------------------------
  static constexpr uint32_t DEFAULT_DEBOUNCE_MS = 20;
  static constexpr uint32_t DEFAULT_LONG_MS = 1000;
  static constexpr uint32_t DEFAULT_VLONG_MS = 3000;
  static constexpr uint32_t DEFAULT_DBLCLICK_MS = 300;

  // -------------------------------------------------------------------------
  // Cycle de vie
  // -------------------------------------------------------------------------

  /**
   * @brief Constructeur.
   * @param pin Broche GPIO du bouton.
   * @param activeLow Si true (défaut), le bouton connecte à la masse
   * (INPUT_PULLUP).
   * @param debounceMs Temps de filtrage anti-rebond en ms.
   */
  explicit MyButton(uint8_t pin, bool activeLow = true,
                    uint32_t debounceMs = DEFAULT_DEBOUNCE_MS);

  /**
   * @brief Machine à états. À appeler impérativement dans loop().
   */
  void tick();

  // -------------------------------------------------------------------------
  // Configuration
  // -------------------------------------------------------------------------
  void setDebounce(uint32_t ms);
  void setLongPressThreshold(uint32_t ms);
  void setVeryLongPressThreshold(uint32_t ms);
  void setDoubleClickWindow(uint32_t ms);

  // -------------------------------------------------------------------------
  // API Polling (Lecture d'état)
  // -------------------------------------------------------------------------

  /** @brief Retourne true si le bouton est physiquement appuyé (après
   * filtrage). */
  bool isPressed() const;

  // Ces méthodes retournent true une seule fois par événement (consommation)
  bool popShortPressEvent();
  bool popLongPressEvent();
  bool popVeryLongPressEvent();
  bool popDoubleClickEvent();

  // -------------------------------------------------------------------------
  // API Callbacks (Événementiel)
  // -------------------------------------------------------------------------
  void onShortPress(ButtonCallback cb);
  void onLongPress(ButtonCallback cb);
  void onVeryLongPress(ButtonCallback cb);
  void onDoubleClick(ButtonCallback cb);

private:
  // --- Configuration ---
  uint8_t m_pin;
  bool m_activeLow;
  uint32_t m_debounceMs;
  uint32_t m_longMs;
  uint32_t m_vlongMs;
  uint32_t m_dblMs;

  // --- États ---
  bool m_isPressed = false;      ///< État stable
  bool m_lastRawState = false;   ///< État brut précédent
  bool m_longTriggered = false;  ///< Verrou pour ne pas répéter l'event Long
  bool m_vlongTriggered = false; ///< Verrou pour ne pas répéter l'event VLong
  bool m_waitingDouble = false;  ///< En attente du second clic ?

  // --- Timers ---
  uint32_t m_timeStateChange =
      0; ///< Dernier changement électrique (pour debounce)
  uint32_t m_timePressStart = 0; ///< Début de l'appui stable
  uint32_t m_timeRelease =
      0; ///< Moment du relâchement (pour timeout double clic)

  // --- Events (Polling) ---
  bool m_evtShort = false;
  bool m_evtLong = false;
  bool m_evtVLong = false;
  bool m_evtDouble = false;

  // --- Callbacks ---
  ButtonCallback m_cbShort = nullptr;
  ButtonCallback m_cbLong = nullptr;
  ButtonCallback m_cbVLong = nullptr;
  ButtonCallback m_cbDouble = nullptr;
};
