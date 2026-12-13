## 📌 Project Overview

**Project Name:**  Combat Forge

Combat Forge lets users simulate battles with customizable characters, each with different classes, attributes, and resources. They can participate in two-player or AI-controlled combat while progressing their character through victories and defeats. The program also includes a large-scale automatic combat simulation to test how classes fare against each other. 

---
## 🚀 Features Added

### Combat Resource Consumption and Regeneration

Combat actions now consume resources, and characters regenerate resources after completed combat rounds.

|Combat Action|Resource|Cost|
|---|---|---|
|Physical Attack|Stamina|35|
|Magical Attack|Mana|25|
|Healing|Mana|30|
|Pass Turn|None|0|

Both player-controlled and AI-controlled characters must have sufficient resources to perform combat actions. Invalid actions do not advance the current turn, and AI-controlled characters pass their turn when no other actions are available.

---

### Character Progression

Characters now gain a level following combat victories and lose a level following defeats, with a minimum level of one. Characters also track victories, defeats, total battles, and win rates.

|Statistic|Increase|
|---|---|
|Maximum Health|+10|
|Maximum Stamina|+5|
|Maximum Mana|+5|
|All Primary Attributes|+1|

Leveling up increases the character's maximum resources and attributes and adds attribute bonuses based on their class.

|Character Class|Attribute|Additional Bonus|
|---|---|---|
|Warrior|Strength|+5|
|Ranger|Dexterity|+5|
|Mage|Intelligence|+5|
|Custom|None|0|
|No Class|None|0|

Victorious characters fully restore Stamina and Mana and recover up to 25% of their maximum Health. Defeated characters lose a single level and the bonuses that came with it if they are above level one. They also fully restore all resources.

Temporary random opponents and manually terminated combat are excluded from character progression.

---

### Character Progression Reporting

Progression reports display previous and updated character levels, combat records, resources, and attributes following combat victories and defeats. Color-coded values identify increases, decreases, and unchanged statistics.

Player defeat messages and post-combat resource recovery information were also added.

---

### Large-Scale Combat Simulation

Implemented automated AI versus AI combat simulations between all three predefined character classes.

- Six character class matchup combinations.    
- 100 battles per matchup, totaling 600 battles per execution.    
- Maximum of 100 rounds per battle.    
- Newly generated characters for each battle.    
- Alternating starting combat participants.    
- Tracking of victories, draws, rounds, turns, combat actions, damage, healing, resource consumption, regeneration, and depletion.
    

This system was originally intended for testing and balancing but was later adapted into a feature. A user interface was added to make the results more appealing and easier to read. Combat balancing is planned for Week 4.

Current results from large-scale testing involving 30,000 battles show major balancing issues that need to be addressed.

- Warrior has a 99% win rate against Mage and a 100% win rate against Ranger.    
- Mage has a 100% win rate against Ranger.    
- Ranger has not won against Warrior or Mage during these tests.
    

---

### Console and Usability Improvements

- Implemented reusable colored console output.    
- Added Health, Stamina, and Mana progress bars `[#########-----]`.    
- Added character levels, combat records, and regeneration rates to character displays.    
- Added read-only character browsing through the View All Characters menu option.    
- Added cancellation options during character creation.    
- Added combat resource costs and insufficient resource warnings.    
- Added character progression instructions to the combat simulation menu.    
- Added confirmation before manually ending combat.
    

---

## 🧩 System Design Updates

### New Classes and Systems

|Class or System|Responsibility|
|---|---|
|CharacterManager|Manages character creation, storage, selection, browsing, and removal.|
|CharacterEditor|Manages character editing, attributes, and resources.|
|CombatManager|Manages combat participants, turns, actions, outcomes, and character progression.|
|MassSimulation|Performs automated combat simulations and collects combat statistics.|
|ConsoleColor|Provides reusable colored console output.|

### Updated Classes and Systems

- **Character:** Added character levels, combat records, and progression functions.    
- **CharacterStats:** Added resource and attribute progression, class-specific bonuses, and post-combat resource recovery.    
- **CombatSystem:** Added combat resource costs, availability checks, and consumption.    
- **CombatAI:** Updated action selection to account for available resources.    
- **ConsoleUI:** Added colored output, progress bars, progression reports, and expanded character displays.    
- **Utilities:** Improved input validation, confirmation handling, and color-coded error messages.    
- **CharacterTemplate:** Integrated existing character templates into large-scale combat simulations.    
- **Main:** Updated to initialize the new management systems and control main menu navigation.    

---

### Data Structures, Pointers, and References

CharacterManager now maintains the vector used to store user-created characters.

Pointers are used to retrieve stored characters and allow selection functions to return `nullptr` when a selection is cancelled or invalid.

References are still used when modifying characters to ensure changes are reflected in the original stored character objects. Randomly generated opponents are temporary objects and are not added to the character vector.

---

## 🔄 Refactoring Improvements

### TestingSandbox Refactoring

The responsibilities of TestingSandbox were separated into the following systems:

|Previous Responsibility|New Location|
|---|---|
|Character creation, storage, selection, and removal|CharacterManager|
|Character editing, attributes, and resources|CharacterEditor|
|Combat selection, simulations, turns, and actions|CombatManager|
|Remaining console presentation|ConsoleUI|
|Main menu navigation|Main|

TestingSandbox was removed after separating its responsibilities.

---

### Code Organization and Reusability

- Reused existing character stat displays across multiple menus.    
- Created reusable resource progress bar and console color functionality.    
- Reused CombatSystem, CombatAI, and CharacterTemplate within combat simulations.    
- Simplified the main program loop.    
- Organized related functions into logical sections with commented headers.    

```cpp
// ===============================================
// ================= Section Name ================
// ===============================================
```

- Improved variable and function naming.    
- Updated class descriptions and function comments.    
    - Class descriptions are comments near the top of each file describing its purpose and what it does.        
- Removed development testing functionality from the active program and archived it separately so it can be re-added if needed in the future.


---
## 🎯 Input validation improvements

Added validation improvements, including:
- Rejection of empty or whitespace-only strings
- Expanded confirmation support to allow for  y, n, yes, and no, ignoring capitalization
- Color-coded error and warning messages
- Character pointer validation
- Combat resource availability validation
- Minimum character level and stat validation  
---
## 🔥 What Changed and Why

### Program Organization

Separated and removed TestingSandbox by moving its responsibilities into dedicated classes to make the code easier to navigate, maintain, and troubleshoot.
### Meaningful Impacts on Gameplay

- Combat resource consumption and regeneration were implemented to make Stamina and Mana more meaningful during combat, making the player aware of more than just Health.    
- Character progression gives users a reason to participate in battles with their characters and allows for lasting positive and negative effects based on combat outcomes.    
### Combat Testing and Balancing

A large-scale combat simulation was implemented to reduce the time spent manually testing combat. Initially, it was only intended for testing to ensure combat functioned as intended. It was later adapted into a feature and will be used for balancing and QA testing across all predefined character classes.
### Console Presentation and Usability

I implemented colored console output, resource progress bars, and improved menu navigation to make the program easier to use and more visually appealing.
### Input Validation

Input validation was expanded to prevent invalid inputs and actions from affecting program functionality. Color-coded responses also help users identify when they make a mistake or enter invalid information.


---
