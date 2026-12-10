# NeuroEvolution of Augmenting Topologies (NEAT)


Here I will explain the details for this implementation of the <a href="https://gwern.net/doc/reinforcement-learning/exploration/2002-stanley.pdf?utm_source=chatgpt.com">NEAT algorithm</a>
to solve the double inverted pole balancing problem.
The C++ programming language was primarily used along with the openFrameworks library for the GUI.

There are two main parts to this project. The first part is the physics simulation and the second is the actual NEAT algorithm implementation.

<p align="center">
<img src="double-screenshot.png" alt="double-pendulum" width="600"/>
</p>

## Physics Simulation

The state of the system is defined by the position of the cart, the velocity of the cart, the angle of both poles and the angular velocity of both poles.
Additionally, there are masses and lengths defined for each pole.

Here is the video I used to make the calculations: <a href="https://youtu.be/Fo7kuUAHj3s?si=ScwCbmiLb8HLQwNL">Inverted Pendulum</a>

I used a Lagrangian to calculate the coupled derivatives of each one of the state variables. I then used a fourth-order Runge-Kutta to find the future state based on the derivates and the current state.

Here are two snapshots showing the physics simulation in action:

<p align="center">
  <img src="before.png" alt="double-pendulum-before" width="200"/>
  <img src="after.png" alt="double-pendulum-after" width="200"/>
</p>

The first one is the resting state and the second one happens after I apply some force.

## Neat Algorithm

### What is it?

The NEAT algorithm is a NeuroEvolution algorithm that improves based on the genetic algorithm. Most neural networks have a forward pass where the output is computed and then there is a back-propogation
step that finds local minima to slowly improve the algorithm. NEAT does this differently. Instead of having a certain number of hidden nodes and then solving a problem by modifying the weights of the
system, it modifies the topology of the system itself (including the weights).

### How does it work?

This part is much more complicated and involved. At a high-level, each individual network is a Genome. Each Genome has nodes and connections. Nodes only store an id and a value. Connections store the
input node id and the output node id along with the weight of that connection. Connections in NEAT also store innovation numbers. Innovation numbers make sure that there are no duplicate mutations in the
population. This is most important during crossover. Innovation numbers that match are considered the same mutation.

The Population stores many Genomes and runs each genome through a simulation and assigns them fitness based on the fitness function outlined in the NEAT Paper (linked above). This assigns a fitness
based on the time the Genome stays alive and the minimization of movement. The second part of the fitness function prevents it from shaking back and forth very fast which would be an undesired solution to the problem.

### Details
I'll focus the discussion here on the Population class.

The loop that runs every generation is the `run` method. This loop starts by first going through every member of the population and assigning them a fitness based on their performance in the base test (the long pole angle at 1 degree from vertical). The base test is performed by allowing the Genome to choose a force to apply to the cart either left or right with a magnitude of up to 10N. If it ends up with an angle too far from the center or if it goes too far in the x direction, the Genome is disabled. This loop repeats for 1000 times steps or until the Genome is disabled. A fitness score is then calculated and assigned to the Genome.

This process repeats for all members of the population.

### Speciation
Speciation is the next part of the algorithm. There are more details in the official paper but to summarize, speciation allows for innovations in topology to survive multiple generations without being taken out right away. Innovations in topology are almost guaranteed to make the Genome worse initially and the Genome needs time to optimize the topology. By speciating, each Genome is only competing with other Genomes within it's own species. This allows for exploration without a single configuration constantly dominating the population.

To assign each Genome in the population to a species, a compatibility function is used to test whether or not two Genomes are compatible enough to be within the same species. This checks innovation numbers in both Genomes and counts the numbers of mismatches along with the average weight differences of the connections.

Afterwards, the next generation is selected by assigning offspring to each species based on an adjusted fitness value that is based on the species size. Even if a species has a lot of members, by adjusting the fitness value based on species size, the innovations in smaller species are more likely to survive to the next generation.

### Testing

Finally, the best genome of the entire population (the genome with the highest fitness) is tasked with a more rigorous test. Given 625 initial states, the genome is said to have found a solution if it is able to solve at least 200 of these cases.

### Repeat

This process repeats until the testing step succeeds

## Results

I had previously tried the NEAT algorithm to solve an XOR gate (a non-linearly separable problem; it requires at least one hidden node to solve). After many iterations of the implementation I was able to get a successful solve every 1 - 4 attemps on average. What I found was that it almost always got stuck at a local maximum where it had solved 3 of the 4 situations but it took much longer for it to find the last one. It found 3 of the 4 solutions within ~10 generations but then to find the fourth one (in the attempts that succeeded) it took ~150 generations.

After trying out many different random seeds for the double-pole algorithm, I didn't really see a ton of success either. I refactored this project multiple times starting from scratch and although it improved, I kept hitting a wall. After finding a local maximum fitness, the population would optimize for it and stop exploring. For one reason or another, the best genome almost always failed the generalizations with a genome rarely getting a few.

I did, however, find a few successful Genomes. Using a set seed, I got a Genome that is able to survive random placements pretty well. This is the same neural network seen in the picture near the title. I configured the GUI so that if I hit the spacebar, the cart is put at a random location with a slight random tilt on the long pole. This Genome is able to handle itself pretty well but it isn't able to recover from all the random states.

### Room for improvement

If I revisit this project again, I will likely tackle speciation a lot more. It seems like I'm not allowing enough exploration before considering a solution failed. Like I explained in the XOR example, the population found a solution for 3 of the 4 inputs almost right away but really struggled to get over that wall to the fourth, taking hundreds of generations to find a solution. The moment it did, the solution was found within ~4 generations. If I come back to this project, my goal will be to close that gap.

### Try it out!

Of course feel free to clone this repo and run this yourself! I'm using Linux so I'm not sure if this will work for other operating systems. Make sure you have openframeworks installed on your system as well. Thanks for checking this out! 😄
