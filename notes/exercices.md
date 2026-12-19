# Exercices Laforet — Programme 1 semaine

Chaque exercice = une partie du plugin. Recode chaque bloc sans regarder le code actuel.
Verifie ensuite en comparant avec le fichier source.

## Planning

| Jour | Exercices | Objectif |
|------|-----------|----------|
| Lun  | 1, 2      | Comprendre APVTS et init du processor |
| Mar  | 3, 4      | Maitriser le DSP: SmoothedValue + processBlock |
| Mer  | 5, 7      | Tests + verif que tout tient ensemble |
| Jeu  | 6, 8      | Web UI: React slider + bridge JUCE |
| Ven  | 9, 10     | State save/restore + tests avances |
| Sam  | 11, 12    | Thread safety + multi-parametre |
| Dim  | 13, 14    | CMake + build complet from scratch |

---

Finish ## 1. Parameter Layout (PluginProcessor.cpp)

**But:** Creer un parametre "gain" en dB avec APVTS.

**Ce que tu dois savoir:**
- `AudioProcessorValueTreeState` (APVTS) gere les parametres du plugin
- `AudioParameterFloat` = un parametre flottant avec range min/max/default
- `ParameterID{"gain", 1}` = identifiant unique + version (1 = version schema)
- Le range -60 a 20 = decibels (standard audio: -60dB quasi silence, 0dB unity, +20dB boost)

**Exercice:** Ecris une fonction `createParameterLayout()` qui retourne un layout avec:
- Un parametre float "gain", nom affiche "Gain"
- Range: -60 a +20
- Valeur par defaut: 1.0 (= +1 dB, quasi unity)

```cpp
// Signature:
static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

// Indices:
// - std::make_unique<juce::AudioParameterFloat>(...)
// - juce::ParameterID{"nom", version}
// - layout.add(...)
```

---

Finish ## 2. Constructeur du Processor (PluginProcessor.cpp)

**But:** Initialiser le processor avec buses audio + APVTS + pointeur vers parametre.

**Ce que tu dois savoir:**
- `BusesProperties` configure les entrees/sorties audio (stereo in + stereo out)
- APVTS se construit avec: reference au processor, undo manager (nullptr ok), nom de l'arbre, layout
- `getRawParameterValue("gain")` retourne `std::atomic<float>*` — lecture thread-safe depuis l'audio thread

**Exercice:** Ecris le constructeur de `AudioPluginAudioProcessor` qui:
1. Configure buses stereo in + stereo out
2. Initialise `apvts` dans la member initializer list
3. Stocke le pointeur atomique vers "gain" dans `gainParameter`

```cpp
// Indices:
// - AudioProcessor(BusesProperties().withInput(...).withOutput(...))
// - apvts(*this, nullptr, "Parameters", createParameterLayout())
// - gainParameter = apvts.getRawParameterValue("gain")
```

---

## 3. prepareToPlay (PluginProcessor.cpp)

**But:** Initialiser le SmoothedValue avant que l'audio commence.

**Ce que tu dois savoir:**
- `SmoothedValue` lisse les changements de valeur pour eviter les clics audio
- `reset(sampleRate, rampTimeSeconds)` = configure le temps de lissage (0.02s = 20ms)
- `setCurrentAndTargetValue(x)` = set valeur initiale sans rampe
- `Decibels::decibelsToGain(dB)` convertit dB en multiplicateur lineaire
  - 0 dB -> 1.0
  - -6 dB -> 0.5
  - -60 dB -> 0.001
  - +20 dB -> 10.0

**Exercice:** Ecris `prepareToPlay` qui:
1. Reset smoothedGain avec sampleRate et 20ms de rampe
2. Set valeur initiale depuis gainParameter (convertir dB -> lineaire)

```cpp
// Signature:
void prepareToPlay(double sampleRate, int samplesPerBlock) override;

// Indices:
// - smoothedGain.reset(sampleRate, 0.02)
// - smoothedGain.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(...))
// - gainParameter->load() lit la valeur atomique
```

---

## 4. processBlock (PluginProcessor.cpp)

**But:** Appliquer le gain sur chaque sample du buffer audio.

**Ce que tu dois savoir:**
- `processBlock` est appele ~86 fois/seconde a 44100Hz/512 samples
- On lit le parametre, on le convertit en lineaire, on set comme target du SmoothedValue
- Boucle externe = samples (pour que le lissage avance correctement)
- Boucle interne = channels (meme gain pour tous les channels d'un meme sample)
- `getWritePointer(channel)[sample]` = acces direct au sample

**Exercice:** Ecris `processBlock` qui:
1. Lit gainParameter, convertit en lineaire, set comme target
2. Pour chaque sample: recupere la prochaine valeur lissee
3. Pour chaque channel: multiplie le sample par le gain

```cpp
// Signature:
void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages);

// Indices:
// - smoothedGain.setTargetValue(juce::Decibels::decibelsToGain(gainParameter->load()))
// - smoothedGain.getNextValue() dans la boucle sample
// - buffer.getWritePointer(channel)[sample] *= gain
```

**Piege courant:** Si tu mets la boucle channel en externe et sample en interne,
le SmoothedValue avance N fois trop vite (N = nombre de channels).

---

## 5. Resource Provider — Web UI (PluginEditor.cpp)

**But:** Servir les fichiers web (HTML/JS/CSS) depuis les donnees binaires embarquees.

**Ce que tu dois savoir:**
- `juce_add_binary_data` (CMake) compile les fichiers de gui/web/dist/ en donnees C++
- `WebUIData::namedResourceList` = tableau des noms de ressources
- `WebUIData::originalFilenames` = noms de fichiers originaux
- `WebUIData::getNamedResource(name, size)` = retourne pointeur + taille
- URL "/" doit servir "index.html"
- Les assets sont dans "/assets/index.js" etc — matching par nom de fichier

**Exercice:** Ecris `getResource(url)` qui:
1. Transforme "/" en "index.html"
2. Parcourt les ressources binaires
3. Match par nom de fichier (complet ou basename)
4. Retourne Resource{bytes, mime} ou nullopt

```cpp
// Signature:
std::optional<juce::WebBrowserComponent::Resource> getResource(const juce::String& url);

// Indices:
// - url.fromFirstOccurrenceOf("/", false, false)
// - WebUIData::namedResourceListSize, originalFilenames[i]
// - reinterpret_cast<const std::byte*>(data)
// - getMimeForExtension(getExtension(filename))
```

---

## 6. Web UI — React Slider (gui/web/src/App.tsx)

**But:** Creer un slider React qui communique avec le parametre JUCE.

**Ce que tu dois savoir:**
- `@juce-framework/webview` injecte un bridge JS <-> C++ natif
- `Juce.getSliderState("gainSlider")` retourne un objet state lie au `WebSliderRelay` C++
- `getNormalisedValue()` / `setNormalisedValue()` = valeur 0-1
- `sliderDragStarted()` / `sliderDragEnded()` = notifie le host (pour undo/automation)
- `valueChangedEvent` / `propertiesChangedEvent` = listeners pour updates depuis C++
- `ControlParameterIndexUpdater` = permet au host (DAW) de savoir quel parametre est survole

**Exercice:** Ecris un composant `GainSlider` qui:
1. Recupere le slider state depuis JUCE
2. Affiche un `<input type="range">` min=0 max=1
3. Ecoute les changements de valeur (C++ -> JS)
4. Envoie les changements (JS -> C++)
5. Appelle dragStarted/dragEnded sur mouseDown/mouseUp

```tsx
// Indices:
// - const sliderState = Juce.getSliderState("gainSlider")
// - useState + useEffect pour sync
// - sliderState.valueChangedEvent.addListener(callback)
// - sliderState.setNormalisedValue(newValue)
// - sliderState.properties.name, .label, .parameterIndex
```

---

## 7. Test DSP (tests/src/informationTests.cpp)

**But:** Verifier que processBlock applique correctement le gain.

**Ce que tu dois savoir:**
- Creer un processor, appeler `prepareToPlay` AVANT `processBlock`
- `getParameter("gain")` retourne `RangedAudioParameter*`
- `setValueNotifyingHost(0.5f)` = valeur normalisee 0-1 (0.5 = milieu du range = -20dB)
- -20 dB lineaire = ~0.1, donc 0.5f * 0.1 = ~0.05f
- Verifier que les samples ne sont pas zero apres processBlock

**Exercice:** Ecris un test Catch2 "Test DSP" qui:
1. Cree un processor + buffer stereo 512 samples
2. Remplit le buffer avec 0.5f
3. Set gain a 0.5 normalise
4. Appelle prepareToPlay puis processBlock
5. Verifie que chaque sample != 0

```cpp
// Indices:
// - AudioPluginAudioProcessor laforet;
// - laforet.prepareToPlay(44100.0, 512);
// - auto* param = laforet.apvts.getParameter("gain");
// - param->setValueNotifyingHost(0.5f);
// - laforet.processBlock(buffer, midi);
// - REQUIRE(buffer.getSample(i, j) != 0.0f);
```

---

## Ordre recommande

1. Parameter Layout (base de tout)
2. Constructeur (branche le parametre)
3. prepareToPlay (init audio)
4. processBlock (coeur DSP)
5. Test DSP (verifie que 1-4 marchent)
6. Resource Provider (sert le web UI)
7. React Slider (interface utilisateur)

Chaque exercice depend du precedent. Si un bloc coince, relis la section "Ce que tu dois savoir".

---

## 8. WebBrowserComponent Setup (PluginEditor.h + .cpp)

**Jour: Jeudi**

**But:** Configurer le WebBrowserComponent avec resource provider, native integration, et slider relay.

**Ce que tu dois savoir:**
- `WebBrowserComponent::Options` chaine les options avec `.withX().withY()`
- `withNativeIntegrationEnabled()` active le bridge JS <-> C++ (obligatoire pour `@juce-framework/webview`)
- `WebSliderRelay{"gainSlider"}` cree un relay nomme — doit matcher `Juce.getSliderState("gainSlider")` cote JS
- `WebControlParameterIndexReceiver` permet au DAW de savoir quel parametre est sous la souris
- `withOptionsFrom(relay)` enregistre le relay dans le webview
- `withResourceProvider(callback, origin)` enregistre le callback qui sert les fichiers
- En mode dev (`!HAS_WEB_UI_DATA`): `goToURL("http://localhost:5173/")` tape sur Vite
- En mode prod (`HAS_WEB_UI_DATA`): `goToURL(getResourceProviderRoot())` utilise le resource provider
- `WebSliderParameterAttachment` lie un relay a un parametre APVTS (comme `SliderAttachment` classique)
- Sur Linux, pas de `Backend::webview2` — c'est WebKitGTK, donc guard avec `#if JUCE_WINDOWS`

**Exercice:** Ecris la classe `AudioPluginAudioProcessorEditor` avec:
1. Un `SinglePageBrowser` (heritage de `WebBrowserComponent`) avec `pageAboutToLoad` qui bloque la navigation externe
2. Un `WebSliderRelay` nomme "gainSlider"
3. Un `WebControlParameterIndexReceiver`
4. Options du webview: native integration + relay + resource provider
5. Constructeur: `addAndMakeVisible`, `goToURL` conditionnel, `setSize`
6. `WebSliderParameterAttachment` qui lie relay au parametre "gain"

```cpp
// Indices:
// - SinglePageBrowser herite WebBrowserComponent, override pageAboutToLoad
// - pageAboutToLoad retourne true seulement pour localDevServerAddress ou getResourceProviderRoot()
// - Options{}.withNativeIntegrationEnabled().withOptionsFrom(relay).withResourceProvider(...)
// - WebSliderParameterAttachment(parameter, relay, undoManager) dans la member initializer list
// - gainAttachment(*processorRef.apvts.getParameter("gain"), gainSliderRelay, processorRef.apvts.undoManager)
```

**Piege courant:** `WebSliderParameterAttachment` doit etre declare APRES le webComponent dans le header
(ordre de destruction C++ = inverse de declaration, le relay doit survivre a l'attachment).

---

## 9. State Save/Restore (PluginProcessor.cpp)

**Jour: Vendredi**

**But:** Sauvegarder et restaurer les parametres quand le DAW sauvegarde un projet.

**Ce que tu dois savoir:**
- `getStateInformation` est appele quand le DAW sauvegarde (File > Save)
- `setStateInformation` est appele quand le DAW charge (File > Open)
- APVTS a `copyState()` qui retourne un `ValueTree`
- `ValueTree` se serialise en XML
- `juce::AudioProcessor::copyXmlToBinary` / `getXmlFromBinary` = helpers JUCE

**Exercice:** Implemente les deux fonctions:

`getStateInformation`:
1. Copie le state de APVTS en ValueTree
2. Convertit en XML
3. Copie le XML dans le MemoryBlock de sortie

`setStateInformation`:
1. Recupere le XML depuis le buffer binaire
2. Verifie que le XML est valide et que le tag racine match
3. Remplace le state de APVTS

```cpp
// Indices getStateInformation:
// - auto state = apvts.copyState();
// - auto xml = state.createXml();
// - copyXmlToBinary(*xml, destData);

// Indices setStateInformation:
// - auto xml = getXmlFromBinary(data, sizeInBytes);
// - if (xml != nullptr && xml->hasTagName(apvts.state.getType()))
// - apvts.replaceState(juce::ValueTree::fromXml(*xml));
```

---

## 10. Tests avances (tests/src/informationTests.cpp)

**Jour: Vendredi**

**But:** Couvrir tous les cas limites du gain.

**Ce que tu dois savoir:**
- Valeur normalisee 0.0 = -60 dB = quasi silence (gain lineaire ~0.001)
- Valeur normalisee 0.75 = 0 dB = unity (gain lineaire 1.0)
- Valeur normalisee 1.0 = +20 dB = boost (gain lineaire 10.0)
- `Catch2::Approx` pour comparer des floats avec tolerance
- State save/restore testable: `getStateInformation` puis `setStateInformation` sur nouvelle instance

**Exercice:** Ecris ces tests:

1. **Unity gain** — set gain normalise a 0.75 (0dB), verifie samples inchanges
2. **Silence** — set gain normalise a 0.0 (-60dB), verifie samples quasi zero (< 0.001)
3. **Boost** — set gain normalise a 1.0 (+20dB), verifie samples > valeur originale
4. **Buffer silence** — input tout zero, verifie output tout zero quel que soit le gain
5. **State roundtrip** — save state, creer nouveau processor, restore, verifier que gain est identique

```cpp
// Indices:
// - REQUIRE(buffer.getSample(0, 0) == Catch::Approx(0.5f).margin(0.01f));  // unity
// - REQUIRE(std::abs(buffer.getSample(0, 0)) < 0.001f);  // silence
// - REQUIRE(buffer.getSample(0, 0) > 0.5f);  // boost
// - juce::MemoryBlock stateData; processor1.getStateInformation(stateData);
// - processor2.setStateInformation(stateData.getData(), (int)stateData.getSize());
```

---

## 11. Thread Safety (theorie + code review)

**Jour: Samedi**

**But:** Comprendre pourquoi certains choix dans le code.

**Ce que tu dois savoir:**
- Audio thread = temps reel, ne doit JAMAIS bloquer (pas de malloc, mutex, IO)
- GUI thread = thread principal, gere les events UI
- `std::atomic<float>` = lecture/ecriture sans lock, OK sur audio thread
- `SmoothedValue` = pas thread-safe en soi, mais utilise seulement sur audio thread donc OK
- `getRawParameterValue` retourne `std::atomic<float>*` — le GUI ecrit, l'audio lit, pas de lock
- `setValueNotifyingHost` est appele depuis GUI thread — JAMAIS depuis audio thread
- Allouer memoire dans `processBlock` = interdit (pas de `new`, `make_unique`, `vector.push_back`)

**Exercice (sans coder):** Reponds a ces questions:

1. Pourquoi `gainParameter` est `std::atomic<float>*` et pas `float*`?
2. Pourquoi `SmoothedValue` est un membre et pas une variable locale dans processBlock?
3. Que se passe-t-il si tu appelles `std::vector<float> temp(512)` dans processBlock?
4. Pourquoi l'ordre des boucles (sample externe, channel interne) est important pour SmoothedValue?
5. Est-ce que `apvts.getParameter("gain")->setValue(0.5f)` est safe depuis l'audio thread?

```
// Reponses attendues (a verifier apres reflexion):
// 1. Deux threads (audio + GUI) lisent/ecrivent la meme valeur. Sans atomic = data race = UB.
// 2. Local = reset a chaque appel = pas de lissage entre les blocs. Membre = etat persiste.
// 3. Allocation memoire = appel systeme = latence imprevisible = glitch audio.
// 4. getNextValue() avance le lissage d'un pas. Si channel externe: avance numChannels fois par sample.
// 5. Non. setValue notifie les listeners sur le message thread. Depuis audio thread = deadlock possible.
```

---

## 12. Multi-parametre (PluginProcessor.cpp + .h)

**Jour: Samedi**

**But:** Ajouter un deuxieme parametre et structurer le code pour scaler.

**Ce que tu dois savoir:**
- Meme pattern que gain: AudioParameterFloat + atomic pointer + SmoothedValue
- `AudioParameterChoice` = parametre avec choix (ex: type de filtre)
- `AudioParameterBool` = on/off (ex: bypass)
- `NormalisableRange<float>(min, max, step, skew)` = range avec skew factor pour les frequences
  - skew < 1.0 = plus de resolution dans les basses valeurs (utile pour frequence)
  - skew = 1.0 = lineaire

**Exercice:** Ajoute un parametre "pan" au plugin:
1. Range: -1.0 (gauche) a +1.0 (droite), default 0.0 (centre)
2. Ajouter dans `createParameterLayout`
3. Stocker `panParameter` comme `std::atomic<float>*`
4. Ajouter `smoothedPan` comme membre
5. Init dans `prepareToPlay`
6. Appliquer dans `processBlock`:
   - Channel gauche (0): `sample *= (1.0 - pan) * 0.5` quand pan > 0
   - Channel droit (1): `sample *= (1.0 + pan) * 0.5` quand pan < 0
   - Formule complete: `leftGain = cos((pan + 1) * pi/4)`, `rightGain = sin((pan + 1) * pi/4)`
7. Ajouter un `WebSliderRelay` + `WebSliderParameterAttachment` dans l'editor
8. Ajouter un slider React pour le pan

```cpp
// Indices processBlock pan (formule simple):
// float panValue = smoothedPan.getNextValue();
// float leftGain = std::min(1.0f, 1.0f - panValue);
// float rightGain = std::min(1.0f, 1.0f + panValue);
// Si channel == 0: *= leftGain
// Si channel == 1: *= rightGain
```

---

## 13. CMakeLists.txt (CMakeLists.txt)

**Jour: Dimanche**

**But:** Comprendre et reconstruire le systeme de build.

**Ce que tu dois savoir:**
- `FetchContent_Declare` + `FetchContent_MakeAvailable` = telecharge et build des deps (JUCE, Catch2)
- `juce_add_plugin` = cree les targets pour chaque format (VST3, AU, Standalone)
  - `NEEDS_WEB_BROWSER TRUE` = active WebBrowserComponent
  - `COPY_PLUGIN_AFTER_BUILD TRUE` = installe le VST3 dans le dossier systeme
  - `FORMATS AU VST3 Standalone` = quels formats build
- `juce_add_binary_data` = compile des fichiers en donnees C++ (namespace + header)
- `INTERFACE` library = pas de compilation propre, juste des flags/sources propagees aux dependants
- `target_compile_definitions` = definit des macros (#define)
- `GLOB_RECURSE` = collecte tous les fichiers matchant un pattern

**Exercice:** Ecris un CMakeLists.txt from scratch qui:
1. Fetch JUCE 9.0.6 et Catch2 v3.8.1
2. Cree un plugin "laforet" avec formats AU VST3 Standalone
3. Cree une library INTERFACE "SharedCode" avec les sources engine/, gui/, pluginprocess/
4. Conditionne WebUIData sur l'existence de gui/web/dist/index.html
5. Link SharedCode au plugin
6. Cree un executable Tests qui link Catch2 + SharedCode
7. Active CTest + catch_discover_tests

```cmake
# Indices:
# - cmake_minimum_required(VERSION 3.25)
# - FetchContent_Declare(JUCE GIT_REPOSITORY ... GIT_TAG 9.0.6 GIT_SHALLOW TRUE)
# - juce_add_plugin("${PROJECT_NAME}" COMPANY_NAME ... FORMATS ... NEEDS_WEB_BROWSER TRUE)
# - file(GLOB_RECURSE Sources CONFIGURE_DEPENDS "dir/*.cpp" "dir/*.h")
# - if(EXISTS "${path}") ... endif()
# - juce_add_binary_data(WebUIData HEADER_NAME "WebUIData.h" NAMESPACE WebUIData SOURCES ...)
# - $<$<BOOL:${VAR}>:DEFINITION> = generator expression conditionnelle
```

---

## 14. Build complet from scratch (tout)

**Jour: Dimanche**

**But:** Reconstruire tout le projet depuis un dossier vide.

**Exercice:**
1. Cree un nouveau dossier vide
2. Ecris tous les fichiers dans l'ordre:
   - `VERSION` (juste "0.0.1")
   - `CMakeLists.txt` (exercice 13)
   - `pluginprocess/PluginProcessor.h` + `.cpp` (exercices 1-4, 9)
   - `gui/PluginEditor.h` + `.cpp` (exercices 5, 8)
   - `gui/web/package.json` + `vite.config.ts` + `index.html` + `src/App.tsx` + `src/main.tsx` (exercice 6)
   - `tests/src/informationTests.cpp` (exercices 7, 10)
3. `cd gui/web && npm install && npm run build`
4. `cmake -B build -DCMAKE_BUILD_TYPE=Debug`
5. `cmake --build build -j$(nproc)`
6. `cd build && ctest`
7. `./build/laforet_artefacts/Debug/Standalone/laforet`

**Critere de reussite:** Standalone s'ouvre, slider bouge, son passe avec gain applique.

Si tu bloques: compare avec les fichiers du repo original. Mais essaie d'abord sans regarder.

---

## Ordre recommande (planning semaine)

### Lundi — Fondations
1. Parameter Layout (base de tout)
2. Constructeur (branche le parametre)

### Mardi — DSP
3. prepareToPlay (init audio)
4. processBlock (coeur DSP)

### Mercredi — Verification
5. Resource Provider (sert le web UI)
7. Test DSP (verifie que 1-4 marchent)

### Jeudi — Interface
6. React Slider (interface utilisateur)
8. WebBrowserComponent Setup (pont C++ <-> JS)

### Vendredi — Persistence + tests robustes
9. State Save/Restore
10. Tests avances (tous les cas limites)

### Samedi — Profondeur
11. Thread Safety (theorie)
12. Multi-parametre (pan)

### Dimanche — Synthese
13. CMake from scratch
14. Build complet from scratch
