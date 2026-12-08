This is a deliberately rubbish "game". It works as follows.

There are two human gamers. Each of them control one player, of Fighter
class. Their names are hardcoded "alice" and "bob", and they have some
randomly generated max health and attack power.

They take turn to carry out some actions. In each turn, before anything 
else happens, they have some probability of encountering a "doctor",
a NPC (non-player character) of Healer class who (for no reason at all)
offers to heal them.

Next, they have some probability of picking up some objects. Items 
picked up by someone will not be available to any players' subsequent 
visits.

Then, the gamer is then prompted if they want to use any objects they have 
in their inventory. They can "use" at most one object each round. The 
exact behaviour depends on the implementation in GameEntities.cpp, which 
is not shown to you. You DO NOT need to mimic the same behaviour 
(seriously, please don't mimic it). Among other things, it has weird 
behaviour such as asking you if you want to use some weapon or armour 
that you are already using.

Then, an attack will happen, and the opponent's health is deducted based 
on some formula that takes into account the attacker's power, their 
weapon in use and the defender's armour(s) in use. Again this part depends
on the implementation in GameEntities.cpp and is not shown to you.
You DO NOT need to mimic the formula.

When one of the player's health reaches 0, the other player wins and 
the game ends.

As you see, it doesn't involve any skill at all, it's just luck.
Please write something more interesting...
