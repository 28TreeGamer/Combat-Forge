# Project & Portfolio 1

### Student First & Last Name

Hello my name is [Chase Green]. I am a student from [Georgia]. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

---

## 📢 &nbsp; Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

- ⚙️ **Overview** - What I worked on this past week
- 🌵 **Challenges** - What problems did I have & how I'm addressing them
- 🏆 **Accomplishments** - What is something I "leveled up" on this week
- 🔮 **Next Steps** - What I plan to prioritize and do next

---

## Week 1

### 1. Progress Update
I have decided that my project will be a modular combat and attribute system with an interactive testing sandbox called Combat Forge. The system will manage health, stamina, mana, combat calculations, healing, and regeneration, with stretch goals of adding armor, resistances, and vulnerabilities. I have created my GitHub repository, Project board, and several Issues. I am currently working on the character class and will begin working on the resource classes afterward. My main challenge so far has been figuring out how to structure these systems in C++ while keeping them modular and reusable.

### 2. Experience Reflection
I have previous game development and production experience, where I have worked with different version control systems and Kanban task boards. Although this is my first time using GitHub Issues and Project boards, they are similar to other tools I have used. Having created similar systems in Unreal Engine has helped me identify the features I need and organize my Issues. I plan to prioritize the core functionality before adding stretch-goal Issues to help prevent scope creep.

### 3. Focus Area
When I joined this program, my main goal was to learn how to translate my existing knowledge of Blueprint visual scripting into C++. Although I have created numerous combat and health systems in Unreal Engine, I still struggle with understanding how classes and systems communicate in C++. I chose this project because it allows me to work with mechanics I already understand while learning a different way to implement them. I plan to improve by comparing my Blueprint workflows to their C++ equivalents and testing each system individually.

### 4. Overview
This past week, I focused on building the core systems for my project. I created a base Resource class and separate Health, Stamina, and Mana classes that inherit from it. I also implemented the CharacterStats class to manage resources and attributes and integrated it into the Character class. Throughout development, I created and ran tests to verify that each system was functioning as intended.

### Challenges
The biggest challenge this week was figuring out how I wanted to structure my classes and have them communicate with each other. At first, I struggled to figure it out, attempted a few different approaches, and was flooded with errors. I ended up taking a break, loading up Unreal Engine, and rebuilding what I had already completed and what I was planning for this milestone.

---

## Week 2 Standup

### 1. Overview
In Unreal, I created structures, actor components, and interfaces. I then started thinking about how I could implement similar functionality and communication in C++. This helped me figure out how to structure my project. The Character class represents the base character I used in Unreal, allowing me to create multiple characters. The CharacterStats class serves a similar purpose to the actor component, while the interfaces helped me visualize how to organize the shared functions within the Resource class. I then separated the resources further into individual classes. Once I figured this out, I made significant progress on my project.

### 2. Accomplishments
I accomplished a lot in my project this week. I created the base Character class, which allows me to create multiple characters, each with their own independent stats and resources. Each character's attributes and resources, such as health, mana, and stamina, are managed through their CharacterStats class. All three resource classes inherit from the base Resource class, making it easier to make changes across multiple resources while sharing common functionality such as adding and subtracting resources, regeneration, restoration, and modifying maximum values. I also added primary attributes to the CharacterStats class that will later influence resource regeneration, maximum values, damage, and healing calculations. Throughout development, I tested the implemented functionality with different values and scenarios to verify the systems worked as intended.

### 3. Next Steps
My next step is to create the main menu and interactive testing sandbox so users can create, store, and select characters. I want users to be able to interact with each character's stats and resources by adding or subtracting resource values, modifying maximum values, and adjusting regeneration rates. Once this functionality is working, I plan to begin implementing combat and healing calculations.

---

## Week 2

### 1. Progress Update
I developed a Console UI and a Testing Sandbox class, implemented the main menu and program loop, and integrated existing system tests into the menu. I also implemented character creation, storage, viewing, and selection within the main menu. Currently, I am focusing on connecting existing systems to the character testing sandbox. My next steps include implementing character and resource modification, improving input validation, and beginning work on basic damage and healing calculations. I have not encountered any major bugs so far this week.

### 2. Project Progress
My program currently features a functional main menu that enables users to create characters, view all existing characters, select individual characters, and run system tests. When a character is created, it is initialized with default stats and resources and stored in a vector. Users can then select a character from a numbered list to view health, stamina, mana, and attributes. I also integrated the testing system into the main menu, allowing me to continue testing previously implemented functionality as I develop new features.

### 3. Usability Improvements
Currently, my program can identify invalid menu selection numbers and notify users when no characters have been created. However, entering invalid input, such as words or numbers with letters, can cause issues. I plan to update these functions so they accept only valid options and give the user feedback on what they did wrong and how to do it correctly. I also plan to create a separate menu for interacting with selected characters, allowing users to access and modify their stats and resources without repeatedly selecting the same character.

### 4. Level Up Goal
Since some of my planned work involves input validation, this will be my primary area of improvement this week. Implementing input validation throughout my project will let me practice and improve my understanding. I also plan to test different types of valid and invalid inputs to identify potential issues and improve how my program handles unexpected user input.

---

## Week 2 Standup

### 1. Overview
This week, I focused on connecting the systems developed during Milestone 1 and expanding the functionality of Combat Forge. I implemented interactive character management, predefined character class templates, resource and attribute modification, turn-based combat simulations, and AI-controlled opponents. I also improved menu navigation, implemented reusable input validation, and expanded system testing.

### 2. Challenges
One of the more challenging parts this week was connecting the different systems to create a functional combat simulation. This involved managing character references, alternating combat turns, applying damage and healing, and determining combat outcomes. I addressed these challenges by breaking the functionality into smaller tasks and testing each system before integrating it into the program.

### 3. Accomplishments
My primary Level Up Goal this week was improving my understanding of input validation. I implemented reusable input validation functions using try/catch exception handling and tested different types of valid and invalid inputs. I also expanded my system testing from 21 to 33 test functions and completed 13 additional manual integration checks. All reviewed tests produced the expected results.

### 4. Next Steps
For Week 3, I plan to focus on expanding the combat system by implementing resource consumption during combat, resource progress bars, and more advanced attribute-based combat calculations. I also plan to improve combat result reporting, begin balancing character classes and combat mechanics, and improve the organization of my existing code.

---

## Week 3

### 1. Progress Update
So far this week, I've focused on refactoring and reorganizing my code. My TestingSandbox class contained much of the project's functionality and became difficult to navigate as it grew. When adding new functionality, I often placed functions at the bottom of the file because I couldn't find a place to add them while keeping it organized. To address this, I separated its functionality into three new classes: CharacterManager, CharacterEditor, and CombatManager. I also moved most of the UI-related code into ConsoleUI and the remaining main menu functionality into main.cpp, allowing me to remove TestingSandbox entirely.

For the remainder of this week, I want to improve input validation and error handling, implement resource consumption during combat, add resource regeneration after each round based on character stats, and implement progress bars for health, stamina, and mana. My main challenge this week was resolving errors caused by moving code between classes. It took some trial and error, reviewing multiple files, and step-by-step debugging to identify and resolve these issues.

### 2. Refactoring Plan
My focus has been on improving class structure and readability and reducing unnecessary repetition. While reorganizing my code, I also cleaned up the menu UI. I intentionally kept some repetitive code within the menu displays. Although the headers and formatting could be moved into a reusable function, keeping them in their individual functions lets me visualize each menu while reading the code. I also plan to review and improve my existing input validation.

### 3. Level Up Goal
My main goal this week is to improve my code organization skills. So far, I have created file filters to organize related files, added detailed comments explaining class responsibilities and functions, and created comment dividers to separate sections within larger files. I have also moved functionality into appropriately named classes and files. I plan to continue applying these practices as I add new functionality to the project.

---

## Week 3 Standup

### 1. Overview
This past week, I refactored my existing code, improved organization, and expanded Combat Forge's functionality. I spent much of my time splitting TestingSandbox into smaller classes, each with its own responsibilities. After refactoring, I focused on combat resource management, character progression, large-scale combat simulations, and improving the program's presentation and usability.

### 2. Improvements
I separated TestingSandbox into three new classes: CharacterManager, CharacterEditor, and CombatManager. I expanded ConsoleUI to separate the program's visual presentation from its functionality. I implemented pointer-based character selection, combat resource consumption and regeneration, and character progression through level-ups, level-downs, and class-specific bonuses.

I implemented a large-scale automated combat simulation for QA testing and character class balancing. To improve the user experience, I added colored console output, resource progress bars, additional character information, improved menu navigation, and expanded input validation. I created Visual Studio filters to organize my files and added comments and section dividers to improve code readability and organization.

### 3. Challenges
The biggest challenge this week was refactoring TestingSandbox. Because it interacted with most of my other files and essentially held the program together, changes often caused errors elsewhere. As I separated its functionality into different classes, I had to update includes and rework how certain functions were called.

At one point, I accidentally moved code into CombatManager instead of CharacterManager. This caused even more errors and took me some time to realize what I had done. While resolving these issues, I started adding comments and section dividers because I was getting tired of losing track of functions or accidentally placing code in the wrong location.

### 4. Accomplishments
My biggest accomplishment this week was learning how to implement a large-scale automated combat simulation. I have worked in Unreal Engine for several years. Still, I have never implemented a testing system capable of running simulations at this scale, and in my previous experience with combat testing and QA, the player or QA tester typically had to run each test and record the results manually. Although I could implement logs to record what happened during testing, the tests themselves still needed to be performed manually.

With MassSimulation, I could simulate 600 battles with a single button press. By running the simulation multiple times and recording the results, I gathered data from 30,000 simulated battles in about one minute. Although I encountered several errors during development, the implementation was not nearly as difficult as I expected. Once I figured out how to implement it, the system worked almost perfectly. Learning how to create this type of automated testing system was my biggest improvement this week, and I would like to explore it further and potentially apply it to future Unreal Engine projects.

### 5. Next Steps
My primary goals for Week 4 are to implement a save-and-load system, improve character progression, and expand and balance combat.

I want to replace the current level-up and level-down system with experience-based progression and implement an endless combat mode where players fight increasingly difficult enemies and encounter bosses.

I would also like to implement attribute-based resource regeneration and combat calculations to give each attribute a more meaningful purpose. My stretch goals include critical hits, accuracy, evasion, damage resistances, damage vulnerabilities, and additional combat mechanics. Depending on the remaining development time, I would like to expand the mass combat simulation to collect more detailed stats and assist with final combat balancing and QA testing.

---

## Week 4

### 1. Project Progress
This week, I faced several challenges with the save and load system but was able to complete it. I kept encountering issues with data not saving properly, saving at the wrong time, or not updating correctly. Testing and running through every available player option to verify that the automatic saving system worked properly took hours. I also reorganized several smaller files, including consolidating all my enum files into a single enum library. I combined the header (.h) and source (.cpp) files of several smaller classes, reducing the total number of files in my project to 26. I also made several menu changes to make the application easier to navigate, added a way to cancel character creation, and added an option to delete the save file and remove all characters, allowing the user to start the program fresh.

I then started working on balancing the character classes using mass combat simulations. I increased the number of simulated battles from 100 to 250 per class matchup, resulting in 1,500 battles per simulation. The simulation includes six unique class matchups, including battles between characters of the same class. My goal was for Warriors to beat Rangers 75% of the time, Mages to beat Warriors 75% of the time, and Rangers to beat Mages 75% of the time. I was willing to accept a win rate between 65% and 85%, as long as all three targeted win rates were within 2.5 percentage points of each other. I was able to achieve consistent win rates of about 65% across all three competitive matchups, but in the opposite direction of what I intended. Rangers beat Warriors, Warriors beat Mages, and Mages beat Rangers about 65% of the time.

I am still working on balancing the classes and have started exploring ways to expand the attribute system so each attribute has a more meaningful purpose. I created a separate Git branch to test these changes without affecting the current working version of my application. Before the final submission, I would also like to implement experience-based character progression instead of leveling based directly on battle outcomes, add AI enemy progression for endless battles so enemies scale with the player's level, and potentially add boss variants if time allows. At this time, I've fixed all known bugs and completed a lot of the polishing. I only have a few remaining features, balancing adjustments, and final testing to complete.

### 2. Reflection & Growth
At the start of this course, during the self-assessment, I said I joined this program to learn how to code and translate my game design experience into C++. I have been a game designer for several years, working on indie games, including projects during my master's program here at Full Sail, where I worked as a project lead and a technical and systems designer. I already knew how to design systems and how I wanted things to work. I just did not know how to implement them in C++.

I am now four months into this program, and this was the first class that let me see whether I could translate what I already knew into what we have been learning. I developed an in-depth combat system with character classes, multiple characters, resource management, attributes, and turn-based combat, while adding features I couldn't previously implement with visual scripting. At first, I thought this would be more challenging, but I found that my previous experience designing systems helped me translate those concepts into C++. Everything I have been able to accomplish throughout this course has given me more confidence in my ability to develop systems using C++.

I want to continue translating my game design knowledge into C++ and further developing my programming skills. I also want to keep developing this project and eventually transition from console applications to developing gameplay systems using C++ in Unreal Engine. I want to integrate those systems with characters and other gameplay systems I have previously built.

### 3. Something You're Exploring
This week, I've been exploring how to use simulations to balance character classes. Originally, my mass combat simulation was part of my automated testing and debugging process to verify that combat worked correctly. I then repurposed that code after I removed my testing file, thinking it might help with balancing. It has been incredibly helpful. Being able to simulate 1,500 battles between different character classes in seconds and immediately review the results lets me see how character changes affect combat. I can quickly make adjustments and retest hundreds of battles without having to play through each one manually.

Balancing is still time-consuming, but having a tool like this makes the process much easier. It feels like having a development tool and an automated QA process combined into a single feature. I'll consider incorporating tools like this into future game projects whenever possible. Having a way to test systems, collect data, and evaluate changes quickly could be incredibly valuable throughout development.


## Week 4 Standup

### 1. Overview
This past week, I focused on completing the remaining features of Combat Forge, balancing combat, refactoring my code, and testing the application. I implemented a character saving and loading system, added random enemy level scaling, improved the combat AI, and made several improvements to the console UI.

### 2. Project Wrap-Up
I combined several smaller classes into header-only files, combined my enumerations into a single library, removed unnecessary dependencies, and reduced repetitive UI code. I also spent a large portion of my time QA testing menu navigation, input validation, character management, saving and loading, combat, and character progression. I addressed the bugs I encountered and resolved the remaining compiler warnings.

### 3. Challenges
My biggest challenge this week was balancing the three character classes. I spent a large amount of time running combat simulations, reviewing results, and adjusting character stats and combat AI. After numerous iterations and millions of simulated battles, I reached a level of balance I was satisfied with while maintaining the intended strengths and weaknesses of each class at level one. Further testing revealed balancing issues at higher character levels, which I moved into the backlog.

### 4. Biggest Takeaway
Throughout this course, I have become more comfortable working with C++ and understanding how to structure and communicate between different systems. However, my biggest takeaway was learning how to develop automated testing systems. Creating a mass combat simulation allowed me to collect large amounts of data, identify balancing issues, and evaluate how individual adjustments affected other systems without manually playing through every encounter.

As a technical and systems designer, I can see how valuable automated testing could be throughout game development. I would like to continue exploring how to develop reusable testing tools that support game designers and QA teams, reduce repetitive manual testing, and help identify issues earlier in development.

### 5. Future Development
If I continue developing Combat Forge, there are several features and improvements I would like to explore:
- Experience-based character progression.
- Improved character progression and class balancing.
- Endless combat encounters.
- Boss encounters.
- Critical hit mechanics.
- Separate melee and ranged combat systems.
- Expanded attribute functionality and scaling.
- Additional improvements to character saving and loading.
I would also like to apply what I have learned throughout this course to C++ development within Unreal Engine and continue exploring automated testing.

---