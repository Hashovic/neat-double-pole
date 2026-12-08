# NeuroEvolution of Augmenting Topologies (NEAT)


Here I will explain the details for this implementation of the <a href="https://gwern.net/doc/reinforcement-learning/exploration/2002-stanley.pdf?utm_source=chatgpt.com">NEAT algorithm</a>
to solve the double pole balancing problem.
The C++ programming language was primarily used along with the openFrameworks library for the GUI.

There are two main parts to this project. The first part is the physics simulation and the second is the actual NEAT algorithm implementation.

<p align="center">
<img src="double-screenshot.png" alt="double-pendulum" width="600"/>
</p>

## Physics Simulation

The state of the system is defined by the position of the cart, the velocity of the cart, the angle of both poles and the angular velocity of both poles.
Additionally, there are masses and lengths defined for each pole.

Here is the video I used to make the calculations: <a href="https://youtu.be/Fo7kuUAHj3s?si=ScwCbmiLb8HLQwNL">Double Inverted Pendulum</a>

I used a Lagrangian to calculate the coupled derivatives of each one of the state variables. I then used a fourth-order Runge-Kutta to find the future state based on the derivates and the current state.

Here is the physics simulation in action:

// INSERT BEFORE IMAGE AND AFTER IMAGE


## Neat Algorithm

### What is it?

The NEAT algorithm is a NeuroEvolution algorithm that improves based on the genetic algorithm. Most neural networks have a forward pass where the output is computed and then there is a back-propogation
step that finds local minima to slowly improve the algorithm. NEAT does this differently. Instead of having a certain number of hidden nodes and then solving a problem by modifying the weights of the
system, it modifies the topology of the system itself. 

### How does it work?

This part is much more complicated and involved. At a high-level, each individual network is a Genome. Each Genome has nodes and connections. Nodes only store an id and a value. Connections store the
input node id and the output node id along with the weight of that connection. Connections in NEAT also store innovation numbers. Innovation numbers make sure that there are no duplicates in the
population. This is most important during crossover. Innovation numbers that match are considered the same mutation.

The Population stores many Genomes and runs each genome through a simulation and assigns them fitness based on the fitness function outlined in the NEAT Paper (linked above). This assigns a fitness
based on the time the Genome stays alive and the minimization of movement. The second part of the fitness function prevents it from shaking back and forth very fast which would be an undesired solution to the problem.

### Details

