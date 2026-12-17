# CSCI 3081w Final Project

Team 010-28, Ryan Hendrickson (hend1037), Brady Higgins (higgi567), Tianle Liu (liu02786), Alex McHugh (mchug166)

## Video

[![Watch the drone delivery simulator demo on YouTube](https://i.ytimg.com/vi/t_7yx8oC22c/hqdefault.jpg)](https://youtu.be/t_7yx8oC22c)

## Overview

This project is a simulation of the University of Minnesota campus where drones pick up and deliver packages that were scheduled by the user. There are other entites included in the simulation such as humans and a helicopter. We extended upon the base code with 4 major features. 

  - Weather Control: adds wind to the simulation that affects drone flight and durability. 
  - Ciphered Mail & Interception: drones carry encrypted packages and a hostile "Sky Reaper" drone tries to capture and decrypt them. 
  - Shipping Priority: allows users to set a package priority upon scheduling a trip, and change that priority at any point before the package is picked up. 
  - Data Collection Manager: records statistics of the entities in the system and saves them as a csv file for future analysis. 

### File Structure

```text
.
├── assets/           Demo video and project diagrams
├── dependencies/     Bundled third-party headers and libraries
├── docs/             Generated HTML and LaTeX documentation
├── service/          C++ simulation backend
│   ├── include/      Backend headers
│   └── src/          Backend implementation
├── web/              Web interface
│   ├── public/       Campus scene and static assets
│   └── src/          TypeScript source
├── Dockerfile        Container build
└── Makefile          Build and run targets
```

## Instructions

### Installation

1. Clone the repo locally:
  ```bash
  git clone git@github.umn.edu:umn-csci-3081w-s25/team-010-28-finalproject.git
  ```

2. Enter the folder and build the Docker image, replacing `my-username` with your Docker username:
  ```bash
  cd team-010-28-finalproject && docker build -t my-username/3081finalproject .
  ```

3. Run the project development server, again replacing `my-username` with your Docker username:
  ```bash
  docker run --rm -it -p 8081:8081 my-username/3081finalproject
  ```

### Docker (Run the Project Using Docker)

1. Pull from Docker Hub
```bash
docker pull bhig/3081finalproject:latest
```

2. Run the container
```bash
docker run --rm -it -p 8081:8081 bhig/3081finalproject:latest
```

[Link to DockerHub Repo](https://hub.docker.com/layers/bhig/3081finalproject/latest/images/sha256:8b9827e60c462ed522eb557cc1983ead2a6a38c06e3e980bd57e22d6b01c57b4?uuid=7EA770E5-C094-40EA-8C05-9584F25E433A)

## Requirements

### Data Collection

  - The DCM shall be continuously accessible.
  - The DCM shall track drone distance traveled.
  - The DCM shall track package delivery count.
  - When the simulation is started, the DCM shall open a .csv file for data storage.
  - While the simulation is running, the DCM shall update statistics to the open data storage file.
  - When the simulation is stopped, summary statistics for each entity shall be saved.
  - When the simulation is stopped, the data storage file shall be closed.
  - If the csv isn’t downloaded while the simulation is running, no large csv shall be kept.
  - When the csv is downloaded, a notification shall be sent to the front end.
  - If there is an error in the data storage, the DCM shall send a notification to the front end. 

### Weather Control

- The simulation shall have a single instance of WeatherControl.
- The WeatherControl instance shall accumulate the time since the last update.
- While the simulation is running, WeatherControl shall update the wind vector once every second.
- If WeatherControl’s wind vector exceeds a magnitude of 200, then the wind vector should be reduced to a magnitude of 200.
- When a Drone’s position is updated, the Drone shall fetch the current wind vector and apply it proportionally to the displacement.
- When a Drone is created in DroneFactory, DroneFactory shall wrap the Drone with a DamageDecorator.
- While a Drone is wrapped in a DamageDecorator, when the Drone’s position is updated, the DamageDecorator shall accumulate the time since the last damage logic was applied.
- When a DamageDecorator reaches one second since the last damage logic was applied, the DamageDecorator shall update the durability of the Drone based on the wind (-1 durability for every 100 units of magnitude per second).
- While a Drone is wrapped in a DamageDecorator, the DamageDecorator shall set the Drone’s speed proportional to the remaining durability of the drone.

### Ciphered Mail and Interception

- When a drone delivery is created the simulation shall make the user choose an encryption algorithm to use (Helix-Vortex Encoding, Chrono-Lattice Cipher, Obelisk-9 Mesh)
- The simulation shall wrap each delivery with a PackageEncryptionDecorator
- While a drone is in the fixed radius of the “Sky Reaper”, the drone shall publish to the “Sky Reaper”
- While a drone is in the fixed radius of the “Sky Reaper”, the simulation shall allow the “Sky Reaper” to observe it and move towards it.
- The “Sky Reaper” shall be an observer and have a fixed observer radius.
- When the “Sky Reaper” is within a minimal distance of a drone, the simulation shall use a random operation based on the chance for each encryption to break 
Helix-Vortex Encoding : 55% to be hacked
Chrono-Lattice Cipher : 39% to be hacked
Obelisk-9 Mesh : 2% to be hacked
- When the “Sky Reaper” successfully cracks an encryption, the delivery is notified as failed, and the drone starts a new delivery
- When the “Sky Reaper” fails to crack an encryption, the drone is marked as safe, the “Sky Reaper” disengages, and the delivery continues as normal.
- The “Sky Reaper” shall only attempt to intercept drones with packages
- The “Sky Reaper” shall only attempt to hack a drone once while in its radius
- The “Sky Reaper” shall only attempt to intercept one drone at a time and it will be the closer one.
- The simulation shall contain only one “Sky Reaper”
- The simulation shall notify what encryption algorithm a delivery gets
- The simulation shall notify whether the “Sky Reaper” succeeds or fails
- The drone shall not attempt to capture another package while near the “Sky Reaper”

### Shipping Priority

- The package shall track the shipping priority state.
- The shipping priority state shall have three concrete levels(No Rush, Standard, and Expedited).
- When the user is scheduling the package, the front-end interface shall require a priority state.
- When the user is scheduling the package, if the user does not specify the priority, the front-end shall set the priority to Standard by default in the request.
- While the package is scheduled and has not been assigned to a drone yet, when the user changes the priority of the package, the package shall issue a state transition for the package.
- The simulation shall track the shipping queue of packages with their delivery status and shipping priority state.
- The shipping queue shall maintain three vectors of packages sorted by priority states.
- When the package is scheduled, the shipping queue shall add the package to the vector by its priority state.
- When the package changes priority state, it shall notify the observer.
- When the package changes priority state, the queue shall remove the package from the original package vector and add it to the new vector corresponding to its state.
- When the drone is available, it shall get the package from the front of the Expedited vector.
- When the drone is available and the Expedited vector is empty, it shall get the package from the front of the Standard vector.
- When the drone is available and the Expedited vector and the Standard vector are empty, it shall get the package from the No Rush vector.
- When the drone is heading to the package, the queue shall remove the package.
- The queue shall inherit the IPublisher.
- When the shipping queue changes, the UI shall display the updated queue, and the queue shall notify the change.

## Design

### Data Collection
To develop the Data Collection extension, a DataCollection class following the Singleton pattern was implemented. This extension allows key entity statistics in the simulation to be tracked. To ensure each entity has access to the same data storage location, the Singleton design pattern was used. Each entity updates their statistics in the csv file every 100 ticks of the simulation, or upon achieving a milestone like package delivery. A summary statistics sheet for each entity in the simulation is also created for an overview of entity statistics. 

### Weather Control

To develop the Weather Control extension, a WeatherControl class following the Singleton pattern was implemented. Its responsibility is to simulate wind and how it might change over time. The wind should affect all of the drones in the same manner, which is why the overarching control model is implemented as a Singleton. The drones in the simulation then use the getInstance method of WeatherControl to get the active instance, and then they fetch and apply the current wind vector.

Another part of the extension is 'damage' to the drones over time, based on the wind, slowing and eventually crashing the drones. This was implemented using the Decorator pattern, wrapping the drone with a DroneDamageDecorator class. It overrides the update method, watching for updates and keeping track of the current durability of the drone. 

### Ciphered Mail and Interception

To develop the Ciphered Mail and Interception extension, a PackageEncryptionDecorator was implemented with the decorator pattern, a SkyReaper IEntity was implemented with the IObserver pattern, and the Drone was altered to use a new kind of IPublisher pattern that sent its IEntity pointer to it's IEntity IObservers. 

The package encryption decorator was used to adhere to the Open/Closed Principle allowing encryption to be layer onto and without altering the base Package class. The SkyReaper was implemented as an IObserver which was a logical choice due to the due to its one-to-many relationship with the Drones and so as to avoid giving global access to all IEntities. New IObserver and IPublisher classes were made so the IPublishers would send their IEntity pointers to their observers when notifying.

### Shipping Priority

To develop this extension, State design pattern is used to represent the Shipping Priorities. The reason to use this case is to avoid complicated modifications on condition checking logic for a finite-state machine. There is an abstract class `ShippingPriority` to hold the interface of the priorities with a basic behavior, setting the context, which is used when the context calls the state transiting method. Within any unqiue priority, the package behaves differently by returning their unique priority levels in an integer. The Package class is the context of the PriorityShipping, along with `setPriority()` to set its state, `changePriority()` to transit the state, and `getPriority()` to get access to the priority level in an integer. The data structure `ShippingQueue` keeps tracks of packages, and simply makes changes of states for the packages by calling package's state-relevant beaviors and applying its own priority queue logic.

The Observer pattern is also used. The `ShippingQueue` is a publisher, who publishes announcements once changes happen to itself.

## Sprint Retrospective

Generally speaking, the Sprint went well, especially the process before integration. As we set a concrete list of tasks and deadlines in Workshop 6, everybody's own extension development stayed within the timeline. The only exception was that one extension was delayed by a few days. The delay was foreseeable and warned in the early stage. Nobody blamed the delay, but discussed another reasonable timeline through communication. One thing that can be improved is that while the extension was in progress, we should have started integrating the other three extensions in parallel to make the teamwork more efficient. Another thing that did not go well was the timeline of integration. Since integration required multiple developers' work and they understood their own extension better, the coordination was inefficient, and the timeline was opaque. We can improve it by trying to understand other extensions earlier, listing what might affect other extensions' behaviors, and communicating together to specify everybody's tasks.

## Jira Board

![Completed Project Jira Board](assets/image.png)

## UML

### Data Collection 

![Data Collection Manager UML Diagram](assets/DataCollection_UML.png)

### Weather Control

![Weather Control UML Diagram](assets/weathercontrol.png)

### Ciphered Mail and Interception

![Ciphered Mail and Interception UML Diagram](assets/cipheredmailinterception.png)

### Shipping Priority

![alt text](assets/shipping_priority.png)
