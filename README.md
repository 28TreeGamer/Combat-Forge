# Project & Portfolio 1

### Student First & Last Name

Hello my name is [Chase Green]. I am a student from [Georgia]. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

<br>

## 📢 &nbsp; Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

⚙️ Overview - What I worked on this past week
<br>
🌵 Challenges - What problems did I have & how I'm addressing them
<br>
🏆 Accomplishments - What is something I "leveled up" on this week
<br>
🔮 Next Steps - What I plan to prioritize and do next

<br>

### Week 1

1. Progress Update
I have decided that my project will be a modular combat and attribute system with an interactive testing sandbox called Combat Forge. The system will manage health, stamina, mana, combat calculations, healing, and regeneration, with stretch goals of adding armor, resistances, and vulnerabilities. I have created my GitHub repository, Project board, and several Issues. I am currently working on the character class and will begin working on the resource classes afterward. My main challenge so far has been figuring out how to structure these systems in C++ while keeping them modular and reusable.

2. Experience Reflection
I have previous game development and production experience, where I have worked with different version control systems and Kanban task boards. Although this is my first time using GitHub Issues and Project boards, they are similar to other tools I have used. Having created similar systems in Unreal Engine has helped me identify the features I need and organize my Issues. I plan to prioritize the core functionality before adding stretch-goal Issues to help prevent scope creep.

3. Focus Area
When I joined this program, my main goal was to learn how to translate my existing knowledge of Blueprint visual scripting into C++. Although I have created numerous combat and health systems in Unreal Engine, I still struggle with understanding how classes and systems communicate in C++. I chose this project because it allows me to work with mechanics I already understand while learning a different way to implement them. I plan to improve by comparing my Blueprint workflows to their C++ equivalents and testing each system individually.

Overview
This past week, I focused on building the core systems for my project. I created a base Resource class and separate Health, Stamina, and Mana classes that inherit from it. I also implemented the CharacterStats class to manage resources and attributes and integrated it into the Character class. Throughout development, I created and ran tests to verify that each system was functioning as intended.

Challenges
The biggest challenge this week was figuring out how I wanted to structure my classes and have them communicate with each other. At first, I struggled to figure it out, attempted a few different approaches, and was flooded with errors. I ended up taking a break, loading up Unreal Engine, and rebuilding what I had already completed and what I was planning for this milestone.

In Unreal, I created structures, actor components, and interfaces. I then started thinking about how I could implement similar functionality and communication in C++. This helped me figure out how to structure my project. The Character class represents the base character I used in Unreal, allowing me to create multiple characters. The CharacterStats class serves a similar purpose to the actor component, while the interfaces helped me visualize how to organize the shared functions within the Resource class. I then separated the resources further into individual classes. Once I figured this out, I made significant progress on my project.

Accomplishments
I accomplished a lot in my project this week. I created the base Character class, which allows me to create multiple characters, each with their own independent stats and resources. Each character's attributes and resources, such as health, mana, and stamina, are managed through their CharacterStats class. All three resource classes inherit from the base Resource class, making it easier to make changes across multiple resources while sharing common functionality such as adding and subtracting resources, regeneration, restoration, and modifying maximum values. I also added primary attributes to the CharacterStats class that will later influence resource regeneration, maximum values, damage, and healing calculations. Throughout development, I tested the implemented functionality with different values and scenarios to verify the systems worked as intended.

Next Steps
My next step is to create the main menu and interactive testing sandbox so users can create, store, and select characters. I want users to be able to interact with each character's stats and resources by adding or subtracting resource values, modifying maximum values, and adjusting regeneration rates. Once this functionality is working, I plan to begin implementing combat and healing calculations.

### Week 2

My next stand up will go here...

### Week 3

Stay tuned, this stand up is coming soon...

### Week 4

My final stand up...
