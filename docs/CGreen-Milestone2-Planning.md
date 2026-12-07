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
  
**What is NOT working or incomplete?**   
→   The following systems are not working or incomplete from milestone 1:
- Main menu functionality and navigation.    
- Interactive character creation, storage, selection, editing, and removal.
- Interactive resource and attribute management.    
- Input validation and error handling.
  
**What feels confusing or messy in your code?**   
→ In the project, the TestingSandbox handles a large portion of the application's functionality and is currently the messiest part of the code. It contains repetitive menu structures and is responsible for managing character interactions, resources, and combat progression. Right now it works as intended, but I would like to eventually separate some responsibilities into additional classes to improve organization, readability, and maintainability. 

---
## 🚀 Feature Planning  
  
List the features you plan to add or improve this week.  
  
### Feature 1  
**Name:**   
→   Interactive Character Management
  
**What does this feature do?**   
→   Allows users to create, store, select, view, edit, and remove characters through an interactive console menu. Users will be able to assign predefined character classes, create custom characters, modify character attributes, and manage individual character resources.

Planned functionality includes:
- Creating and storing multiple characters.    
- Assigning Warrior, Ranger, Mage, Custom, or no character class.    
- Applying predefined character class templates.    
- Viewing and modifying character statistics and attributes.    
- Managing Health, Stamina, and Mana.    
- Removing characters.
  
**Why is this feature important?**   
→   Character management provides the foundation for the combat simulation system. Users need to breate and customize characters to test how different attributes, resources, and character classes affect combat.
  
---
### Feature 2  
**Name:**   
→   Turn-Based Combat Simulation
  
**What does this feature do?**   
→   Allows users to select characters and simulate combat using their attributes and resources. Combat will progress through alternating turns, allowing participants to perform physical attacks, magical attacks, heal themselves, or pass their turn.

Planned functionality includes:
- Physical damage calculations.    
- Magical damage calculations.    
- Healing calculations.    
- Combat participant selection.    
- Turn and round progression.    
- Side-by-side character statistics.    
- Recent combat action reporting.    
- Victory and defeat.    
- Manual combat ending.
  
**Why is this feature important?**   
→   Allows the user to simulate combat and battle opponents, and allows me to test how character attributes affect combat outcomes before introducing more advanced mechanics such as armor, resistances, critical hits, and resource consumption.
  
---
  
### Feature 3 (optional)  
**Name:**   
→   AI combat Opponents
  
**What does this feature do?**   
→   Allows users to simulate combat against AI-controlled opponents. The AI will select combat actions using weighted probabilities based on its assigned character class and current health.

Planned functionality includes:
- Character versus character AI combat.    
- Character versus randomly generated AI opponents.    
- Random selection of predefined character classes.    
- Class-based combat action probabilities.    
- Increased healing probability when health becomes low.    
- Prevention of healing at maximum health.    
- Random opponents that are not added to the user's character list.
  
**Why is this feature important?**   
→   Automated opponents allow users to test combat without manually controlling both participants. This will also provide a foundation for developing more advanced AI behavior, testing character class balance, and evaluating combat mechanics in future milestones.
  
---
## 🧩 System Design Updates  
  
**Will you need to create any new classes? If so, which ones?**   
→   Several new classes will need to be created.
- **ConsoleUI:** Handles the display of menus, combat statistics, and other console information. 
- **Utilities:** Provides reusable functions for input validation, console clearing, and pausing the application.    
- **CharacterTemplate:** Handles predefined character class templates and random opponent generation.    
- **CombatSystem:** Handles physical damage, magical damage, and healing calculations, as well as applying their effects to characters.    
- **CombatAI:** Determines the actions of AI-controlled characters using weighted probabilities based on their character class and current health.
- Enum Classes: 
	- **CharacterClass:** Defines the available character classes.   
	- **CombatAction:** Defines the available actions during combat.

**Will you modify any existing classes? How?**   
→  Multiple classes will continue to get modified as funtinality increases and systems are added.
- **Character:** Add character class assignment, retrieval, and display functionality.    
- **CharacterStats:** Integrate existing attributes and resources into character management and combat calculations.    
- **Resource:** Utilize existing resource modification, consumption, restoration, regeneration, and clamping functionality within character management and combat.    
- **Health:** Utilize existing character health status functionality to determine combat eligibility and win conditions.
  
**What data structures will you use (vectors, 2D vectors, etc.)?**   
→   I will be using vectors to store characters created by the user.
- Each Character object will contain a CharacterStats object that stores its attributes and individual Health, Stamina, and Mana objects.
- I will use references when accessing and modifying existing characters to avoid creating unnecessary copies and ensure that changes made during character management and combat are reflected in the original character.
- Randomly generated opponents will be stored as temporary Character objects rather than being added to the character vector. This will prevent them from appearing in the user's character list after combat.

  
---
## 🔄 Program Flow  
  
**Describe how a user interacts with your program:**  
  
1. **Program starts** → The user is presented with a main menu displaying the available options. Each option is numbered, and the user enters the corresponding number to make a selection.   
2. **User chooses** → The user can create a character, view existing characters, select a character to modify, remove a character, start a combat simulation, run system tests, or exit the program.    
3. **Program responds** → Depending on the selected option, the user is presented with additional menus and instructions. When creating a character, the user can assign a predefined class or customize their own. When entering combat, the user can choose between two-player combat, an AI-controlled character, or a randomly generated opponent. During combat, the user can perform physical attacks, magical attacks, heal, pass their turn, or end the simulation.  
4. **Loop/next step** → The user can continue creating characters, modifying existing characters, and participating in combat simulations without restarting the program. Combat continues until a character is defeated or the user chooses to end the simulation. The user can return to previous menus by entering zero and exit the program by selecting zero from the main menu. 
  
---
## 🎯 Usability Improvements  
  
How will you make your program easier to use this week?  
  
- Clearer prompts:   
→   Provide descriptive prompts and instructions so users understand what information they need to enter. Display confirmation messages when characters are created, modified, or removed. During combat, display the current round, whose turn it is, and the most recent action performed by each character.
  
- Better error handling:   
→   Implement reusable input validation to prevent invalid entries from causing crashes or infinite loops. Provide error messages explaining why an entry is invalid and allow the user to try again. Prevent users from selecting defeated characters, selecting the same character as both combat participants, or accidentally removing a character without confirmation.
  
- Improved menu/navigation:   
→   Organize the application into numbered menus and submenus that group related functionality together. Consistently use zero to return to previous menus, cancel selections, or exit the application. Improve the readability of combat by displaying both characters' statistics side by side, allowing users to easily compare their attributes and resources throughout the simulation.
  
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
  
- [ ]   Implement Character Creation
- [ ]   Implement Character List
- [ ]   Implement Character Selection
- [ ]   Implement Character Editing
- [ ]   Implement Character Removal
- [ ]   Implement Character Stat Display
- [ ]   Implement Selected Character Menu
- [ ]   Implement Input Validation
- [ ]   Create Utilities Class
- [ ]   Implement Interactive Resource Management
- [ ]   Implement Character Class Assignment
- [ ]   Implement Character Class Templates
- [ ]   Create CombatSystem Class
- [ ]   Implement Damage Calculations
- [ ]   Implement Healing Calculations
- [ ]   Implement Combat Simulation Menu
- [ ]   Implement Combat Participant Selection
- [ ]   Implement Combat Status Display
- [ ]   Implement Turn-Based Combat Simulation
- [ ]   Implement Combat Outcome Handling
- [ ]   Implement Random Opponent Generation
- [ ]   Create CombatAI Class
- [ ]   Implement Automated Opponent Behavior
  
---
  
## 🔥 Final Check  
  
Before you start coding, ask yourself:  
  
- [x] Do I know what I’m building this week?   
- [x] Do I know where to start?   
- [x] Did I break my work into small tasks?   
  
If yes → start coding 🚀   
If no → refine your plan first   
  
---
## 😈 Final Thought  
  
> Plan it now… or debug it later.