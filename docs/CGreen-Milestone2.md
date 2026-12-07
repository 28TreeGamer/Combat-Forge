> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**
→   Combat Forge
  
**What does your program currently do? (1–3 sentences)**   
→ Combat Forge currently allows users to simulate and test combat using customizable characters. Users can create characters, assign a predefined class or create a custom class, and modify their stats, resources, and attributes. Users can then battle their created characters through two-player or AI-controlled combat, with the additional option to face a randomly generated opponent.

---
## 🔍 Current Progress Check  
  
**What is working right now?**   
→   The following systems were implemented and tested during Milestone 1:
- Base Resource class.    
- Health, Stamina, and Mana classes.    
- Resource modification, consumption, restoration, and regeneration.    
- Resource value clamping.    
- CharacterStats class with six character attributes.    
- Character class with customizable names and statistics.    
- Character status detection.    
- Initial system testing functionality.
→ The following systems were implemented and tested during Milestone 2:

- Main menu functionality and navigation.    
- Interactive character creation, storage, selection, editing, and removal.    
- Character class assignment and predefined character templates.    
- Interactive resource and attribute management.    
- Reusable input validation and error handling.    
- Physical damage, magical damage, and healing calculations.    
- Turn-based combat simulation.    
- Combat participant selection and validation.    
- AI-controlled combat opponents.    
- Random opponent generation.    
- Combat status and recent action reporting.    
- Combat outcome handling.    
- Expanded system testing functionality.
  
**What is NOT working or incomplete?**   
→   The following systems are planned for future milestones:
- Resource consumption during combat.
- Resource progress bars.
- Advanced attribute-based combat calculations.
- Detailed combat result reporting.
- Character class and combat balancing.
- Saving and loading character data.
  
**What feels confusing or messy in your code?**   
→ In the project, the TestingSandbox handles a large portion of the application's functionality and is currently the messiest part of the code. It contains repetitive menu structures and is responsible for managing character interactions, resources, and combat progression. It also has some of the UI functionality that should be moved to the Console UI class. Right now it works as intended, but I would like to eventually separate some responsibilities into additional classes to improve organization, readability, and maintainability. 

---

## 🚀 Features Added This Week

The following features were implemented during Milestone 2.
### Feature 1

**Name:**  
→ Interactive Character Management

**What does this feature do?**  
→ Allows users to create, store, select, view, edit, and remove characters through an interactive console menu.

Implemented functionality includes:
- Creating and storing multiple characters.
- Assigning Warrior, Ranger, Mage, Custom, or no character class.
- Applying predefined character class templates.
- Viewing and modifying character statistics and attributes.
- Managing Health, Stamina, and Mana.
- Removing characters.
- Character removal confirmation.
- Empty character list handling.

**Why is this feature important?**  
→ Character management provides the foundation for the combat simulation system. Users need to create and customize characters to test how different attributes, resources, and character classes affect combat.
  
---
### Feature 2
**Name:**  
→ Turn-Based Combat Simulation

**What does this feature do?**  
→ Allows users to select characters and simulate combat using their attributes and resources. Combat progresses through alternating turns, allowing participants to perform physical attacks, magical attacks, heal themselves, or pass their turn.

Implemented functionality includes:
- Physical damage calculations based on Strength.
- Magical damage calculations based on Intelligence.
- Healing calculations based on Wisdom.
- Combat participant selection and validation.
- Turn and round progression.
- Side-by-side character statistics.
- Recent combat action reporting.
- Victory and defeat detection.
- Manual combat ending.
- Prevention of characters fighting themselves.
- Prevention of defeated characters entering combat.
- Retaining character resource changes after combat.
- Optional base values for damage and healing calculations.

**Why is this feature important?**  
→ Allows the user to simulate combat and battle opponents, and allows me to test how character attributes affect combat outcomes before introducing more advanced combat mechanics.
  
---
  
### Feature 3 
**Name:**  
→ AI Combat Opponents

**What does this feature do?**  
→ Allows users to simulate combat against AI-controlled opponents. The AI selects combat actions using weighted probabilities based on its assigned character class and current health.

Implemented functionality includes:
- Character versus character AI combat.
- Character versus randomly generated AI opponents.
- Random selection of predefined character classes.
- Class-based combat action probabilities.
- Increased healing probability when health becomes low.
- Prevention of healing at maximum health.
- Prevention of defeated AI characters performing combat actions.
- Random opponents that are not added to the user's character list.

**Why is this feature important?**  
→ Automated opponents allow users to test combat without manually controlling both participants. This also provides a foundation for developing more advanced AI behavior and testing character class balance in future milestones.
  
---

## 🧩 System Design Updates

**What new classes were created?**  
→ Several new classes were created during Milestone 2.

- **ConsoleUI:** Handles the display of menus, combat statistics, and other console information.
- **TestingSandbox:** Manages application flow, character management, resource management, and combat simulations.
- **Utilities:** Provides reusable functions for input validation, console clearing, and pausing the application.
- **CharacterTemplate:** Handles predefined character class templates and random opponent generation.
- **CombatSystem:** Handles physical damage, magical damage, and healing calculations, as well as applying their effects to characters.
- **CombatAI:** Determines the actions of AI-controlled characters using weighted probabilities.
- Enum Classes:
    - **CharacterClass:** Defines the available character classes.
    - **CombatAction:** Defines the available actions during combat.

**What existing classes or systems were modified or integrated?**  
→ Existing classes were modified or integrated into the new systems as functionality increased.

- **Character:** Added character class assignment, retrieval, and display functionality.
- **CharacterStats:** Integrated existing attributes and resources into character management and combat calculations.
- **Resource:** Integrated existing resource modification, consumption, restoration, regeneration, and clamping functionality into the new systems.
- **Health:** Utilized existing character health status functionality to determine combat eligibility and win conditions.
- **Main:** Updated to run the application through TestingSandbox and handle application-level exceptions.
- **Testing:** Expanded system testing from 21 to 33 test functions to verify newly implemented functionality.

**What data structures did you use (vectors, 2D vectors, etc.)?**  
→ I used a vector to store characters created by the user. References are used when accessing and modifying existing characters to avoid creating unnecessary copies and ensure that changes are reflected in the original character.

Randomly generated opponents are stored as temporary Character objects rather than being added to the character vector.
  
---
## 🔄 Program Flow  
  
**Describe how a user interacts with your program:**  
  
1. **Program starts** → The user is presented with a main menu displaying the available options. Each option is numbered, and the user enters the corresponding number to make a selection.   
2. **User chooses** → The user can create a character, view existing characters, select a character to modify, remove a character, start a combat simulation, run system tests, or exit the program.    
3. **Program responds** → Depending on the selected option, the user is presented with additional menus and instructions. When creating a character, the user can assign a predefined class or customize their own. When entering combat, the user can choose between two-player combat, an AI-controlled character, or a randomly generated opponent. During combat, the user can perform physical attacks, magical attacks, heal, pass their turn, or end the simulation.  
4. **Loop/next step** → The user can continue creating characters, modifying existing characters, and participating in combat simulations without restarting the program. Combat continues until a character is defeated or the user chooses to end the simulation. The user can return to previous menus by entering zero and exit the program by selecting zero from the main menu. 
  
---

## 🎯 Usability Improvements

The following usability improvements were implemented during Milestone 2.

- Clearer prompts:  
	→ Implemented descriptive prompts and instructions so users understand what information they need to enter. Added feedback when characters are created, modified, or removed. During combat, the program displays the current round, whose turn it is, and the most recent action performed by each character.

- Better error handling:  
	→ Implemented reusable input validation using try/catch exception handling instead of relying on `cin.clear()` and `cin.ignore()`. Added error messages explaining why an entry is invalid and allowing the user to try again. Prevented users from selecting defeated characters, selecting the same character as both combat participants, or accidentally removing a character without confirmation.

- Improved menu/navigation:  
	→ Organized the application into numbered menus and submenus that group related functionality together. Zero is consistently used to return to previous menus, cancel selections, or exit the application.

- Improved combat display:  
	→ Implemented side-by-side character statistics, allowing users to easily compare character attributes and resources throughout combat.

- Improved console readability:  
	→ Implemented console clearing and pausing to reduce clutter and allow users to review information before continuing.

- Improved main menu presentation:  
	→ Added custom sword and wizard hat ASCII artwork to the main menu along with the application title and developer attribution.

  
---
## ⚠️ Potential Challenges  
  
**What do you think will be the hardest part this week?**   
→   I believe the hardest part will be implementing the combat simulation and ensuring that all the individual systems work together correctly. Managing combat turns, applying damage and healing, determining when combat should end, and implementing AI-controlled opponents will require careful planning and testing. I also anticipate challenges with balancing AI action probabilities and ensuring that changes made to characters during combat are retained afterward.
  
**What is your plan if you get stuck?**   
→   I plan to break larger problems into smaller tasks and test each part individually before integrating it into the rest of the program. I will use the bugger and create additional test functions to identify where problems are occurring.
  
---
  
## 📈 Level Up Goal  
  
**What skill are you focusing on improving this week?**   
→   I want to focus on improving input validation and error handling and not rely on cin.clear() and cin.ignore() for input validation, instead using a try/catch approach 
  
**What will you do to improve it?**   
(e.g., tutorial, practice, debugging, office hours)   
→  I used the class lecture that talked about input validation and try/catch exception handling and used the Week Ahead: assignments advice. I then practiced these techniques by implementing reusable input validation functions throughout the project. I tested as many different input scenarios as I could think of to ensure the validation worked correctly and the program remained functional when users entered invalid information.
  
---
## 🗓️ Task Breakdown (GitHub Issues Planning)  
  
List the tasks you plan to create as GitHub Issues:  
  
- [x]   Implement Character Creation
- [x]   Implement Character List
- [x]   Implement Character Selection
- [x]   Implement Character Editing
- [x]   Implement Character Removal
- [x]   Implement Character Stat Display
- [x]   Implement Selected Character Menu
- [x]   Implement Input Validation
- [x]   Create Utilities Class
- [x]   Implement Interactive Resource Management
- [x]   Implement Character Class Assignment
- [x]   Implement Character Class Templates
- [x]   Create CombatSystem Class
- [x]   Implement Damage Calculations
- [x]   Implement Healing Calculations
- [x]   Implement Combat Simulation Menu
- [x]   Implement Combat Participant Selection
- [x]   Implement Combat Status Display
- [x]   Implement Turn-Based Combat Simulation
- [x]   Implement Combat Outcome Handling
- [x]   Implement Random Opponent Generation
- [x]   Create CombatAI Class
- [x]   Implement Automated Opponent Behavior
  
---


## 🔥 What Changed and Why

During Milestone 1, Combat Forge primarily consisted of the foundational character and resource systems. During Milestone 2, these systems were integrated into an interactive application that allows users to create, customize, manage, and battle characters.

Character management was implemented to allow users to experiment with different character classes, attributes, and resources. A vector was used to store characters without requiring a predetermined number of character slots.

The combat system was implemented to test how character attributes affect damage and healing before introducing more advanced combat mechanics. AI-controlled opponents were added to allow users to simulate combat without manually controlling both participants.

New classes were created to separate responsibilities, improve code organization, and allow functionality to be reused throughout the application.

Input validation and menu navigation were improved to make the application easier to use and prevent unexpected user input from causing crashes or infinite loops.

System testing was expanded from 21 to 33 test functions, and 13 additional manual integration checks were performed to verify that the new systems worked together correctly. All reviewed tests and integration checks produced the expected results.

---
