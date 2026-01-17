/**
 * @file MyButton.cpp
 * @brief Implémentation de la classe MyButton.
 * @author Charles Grenouilloux
 * @copyright MIT
 */

#include "MyButton.h"

// -----------------------------------------------------------------------------
// Constructeur
// -----------------------------------------------------------------------------
MyButton::MyButton(uint8_t pin, bool activeLow, uint32_t debounceMs)
    : m_pin(pin), m_activeLow(activeLow), m_debounceMs(debounceMs),
      m_longMs(DEFAULT_LONG_MS), m_vlongMs(DEFAULT_VLONG_MS),
      m_dblMs(DEFAULT_DBLCLICK_MS) {
  // Configuration du GPIO
  // Note: Arduino gère INPUT_PULLUP sur la plupart des architectures
  pinMode(m_pin, m_activeLow ? INPUT_PULLUP : INPUT);
}

// -----------------------------------------------------------------------------
// Machine à états (Tick)
// -----------------------------------------------------------------------------
void MyButton::tick() {
  const uint32_t now = millis();

  // 1. Lecture physique
  bool raw = digitalRead(m_pin);
  if (m_activeLow) {
    raw = !raw; // Inversion logique : LOW = Appuyé
  }

  // 2. Gestion Anti-Rebond (Debounce)
  if (raw != m_lastRawState) {
    m_lastRawState = raw;
    m_timeStateChange = now;
  }

  // Tant que le signal n'est pas stable depuis debounceMs, on ne fait rien
  if ((now - m_timeStateChange) < m_debounceMs) {
    return;
  }

  // 3. Traitement des Changements d'État Stables
  if (raw != m_isPressed) {
    m_isPressed = raw;

    if (m_isPressed) {
      // ---> FRONT MONTANT (Appui)
      m_timePressStart = now;
      m_longTriggered = false;
      m_vlongTriggered = false;
    } else {
      // ---> FRONT DESCENDANT (Relâchement)
      // Si on n'a pas déclenché d'appui long, c'est potentiellement un clic
      if (!m_longTriggered) {
        if (m_waitingDouble) {
          // C'est le 2ème clic dans la fenêtre !
          m_evtDouble = true;
          if (m_cbDouble)
            m_cbDouble();
          m_waitingDouble = false;
        } else {
          // C'est le 1er clic, on arme l'attente du second
          m_waitingDouble = true;
          m_timeRelease = now;
        }
      }
    }
  }

  // 4. Gestion des États Continus (Bouton maintenu)
  if (m_isPressed) {
    const uint32_t pressDuration = now - m_timePressStart;

    // Détection Long Press
    if (!m_longTriggered && pressDuration >= m_longMs) {
      m_longTriggered = true;
      m_evtLong = true;
      if (m_cbLong)
        m_cbLong();
    }

    // Détection Very Long Press
    if (!m_vlongTriggered && pressDuration >= m_vlongMs) {
      m_vlongTriggered = true;
      m_evtVLong = true;
      if (m_cbVLong)
        m_cbVLong();
    }
  }
  // 5. Gestion Timeout Double Clic (Bouton relâché)
  else {
    // Si on attendait un double clic et que le délai est dépassé...
    if (m_waitingDouble && (now - m_timeRelease > m_dblMs)) {
      m_waitingDouble = false;

      // ... alors on valide que c'était un simple clic
      m_evtShort = true;
      if (m_cbShort)
        m_cbShort();
    }
  }
}

// -----------------------------------------------------------------------------
// Configuration (Setters)
// -----------------------------------------------------------------------------
void MyButton::setDebounce(uint32_t ms) { m_debounceMs = ms; }
void MyButton::setLongPressThreshold(uint32_t ms) { m_longMs = ms; }
void MyButton::setVeryLongPressThreshold(uint32_t ms) { m_vlongMs = ms; }
void MyButton::setDoubleClickWindow(uint32_t ms) { m_dblMs = ms; }

// -----------------------------------------------------------------------------
// Polling (Getters d'événements)
// -----------------------------------------------------------------------------
bool MyButton::isPressed() const { return m_isPressed; }

bool MyButton::popShortPressEvent() {
  if (m_evtShort) {
    m_evtShort = false;
    return true;
  }
  return false;
}

bool MyButton::popLongPressEvent() {
  if (m_evtLong) {
    m_evtLong = false;
    return true;
  }
  return false;
}

bool MyButton::popVeryLongPressEvent() {
  if (m_evtVLong) {
    m_evtVLong = false;
    return true;
  }
  return false;
}

bool MyButton::popDoubleClickEvent() {
  if (m_evtDouble) {
    m_evtDouble = false;
    return true;
  }
  return false;
}

// -----------------------------------------------------------------------------
// Enregistrement Callbacks
// -----------------------------------------------------------------------------
void MyButton::onShortPress(ButtonCallback cb) { m_cbShort = cb; }
void MyButton::onLongPress(ButtonCallback cb) { m_cbLong = cb; }
void MyButton::onVeryLongPress(ButtonCallback cb) { m_cbVLong = cb; }
void MyButton::onDoubleClick(ButtonCallback cb) { m_cbDouble = cb; }
