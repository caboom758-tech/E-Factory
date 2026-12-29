# E-Factory
Major Language: C++ 20
Engine: SDL2

---
**E-Factory** is a deep yet accessible energy management, city-simulation, and logistics game. Your primary goal is to generate electricity, build and maintain a vast network of power plants, supply a dynamically growing city with energy, and solve real-world traffic and supply-chain bottlenecks. When gridlock hits, fuel and resources stop arriving—causing blackouts across the city.

> **Development Scope:** Designed primarily as a **Solo Dev** project. All systems emphasize modular design, systemic depth over hyper-realistic graphics, and iterative expansion.

---

## Table of Contents

* [1. Core Concept & Game Loop](#1-core-concept--game-loop)
* [2. Power Generation & Buildings](#2-power-generation--buildings)
* [3. Dynamic City Simulation](#3-dynamic-city-simulation)
* [4. Traffic & Logistics Simulation](#4-traffic--logistics-simulation)
* [5. Power Grid & Failure Mechanics](#5-power-grid--failure-mechanics)
* [6. Progression & Economy](#6-progression--economy)
* [7. Solo Dev Strategy & Scope](#7-solo-dev-strategy--scope)

---

## 1. Core Concept & Game Loop

The heart of **E-Factory** lies in the constant tension between **growing demand** and **fragile supply chains**.

1. **Generate:** Build power plants and energy infrastructure to meet current demand.
2. **Supply:** Ensure resources (coal, gas, maintenance parts, cooling water) physically reach your plants via roads and rails.
3. **Power the City:** Distribute electricity through substations and power lines to residential, commercial, and industrial zones.
4. **Adapt:** As the city expands, traffic increases, rush hours cause jams, and power demand spikes—forcing you to optimize both your grid and your road network.

---

## 2. Power Generation & Buildings

A wide variety of power plants give players meaningful strategic choices based on cost, footprint, pollution, and resource dependency.

### Fossil Fuel Plants

* **Coal Power Plant:** Cheap and reliable base-load power, but requires constant coal deliveries by truck/train and produces heavy pollution.
* **Natural Gas Turbine:** Fast ramp-up time to handle peak city demand; moderate fuel logistics.
* **Diesel Backup Generator:** Emergency micro-generators for critical districts during blackouts.

### Renewable Energy

* **Solar Farms:** Zero fuel logistics and clean energy, but output drops at night and during cloudy weather.
* **Wind Turbines:** Clean power dependent on dynamic wind speeds; requires large spacing.
* **Hydroelectric Dam:** High, steady output with minimal maintenance, limited to specific river tiles.

### Advanced & High-Tier Plants

* **Nuclear Power Plant:** Massive power output with tiny fuel volume, but requires strict cooling water access, high upfront cost, and safety management.
* **Geothermal Plant:** Consistent base-load energy, restricted to rare map locations.
* **Battery Storage & Substations:** Store excess renewable energy for nighttime or rush-hour spikes and step down voltage safely for city districts.

---

## 3. Dynamic City Simulation

The city is not a static number—it is a living consumer that reacts to your reliability.

* **Zoning Types:**
  * *Residential:* Highest demand in the morning and evening.
  * *Commercial:* Steady daytime demand; drops at night.
  * *Industrial:* High, constant demand and generates heavy freight traffic.
* **Time & Weather Cycles:** Day/night shifts and weather events (heatwaves causing AC spikes, cold snaps, storms) dynamically alter both power consumption and renewable output.
* **City Growth & Happiness:** Reliable power attracts new citizens and businesses, expanding the city automatically. Frequent blackouts lower happiness, reduce tax income, and halt growth.

---

## 4. Traffic & Logistics Simulation

This is what makes **E-Factory** unique: electricity depends directly on physical logistics.

* **Resource Transport:** Fuel trucks, maintenance vans, and construction vehicles share the road network with civilian commuters.
* **Traffic Jams & Gridlock:** As the city grows, intersections clog up—especially during rush hours.
* **Supply Chain Failure:** If a coal truck is stuck in traffic, the power plant runs out of fuel and shuts down. If a repair van cannot reach a damaged transformer, the blackout lasts longer.
* **Traffic Management Tools:**
  * Upgrade dirt roads to multi-lane highways.
  * Build roundabouts, overpasses, and dedicated industrial freight lanes.
  * Introduce rail networks to bypass city street congestion entirely.

---

## 5. Power Grid & Failure Mechanics

Managing the grid itself requires balancing load, capacity, and redundancy.

* **Overloads:** Connecting too many districts to a single line or substation trips breakers and causes localized outages.
* **Cascading Blackouts:** If one plant shuts down due to missing fuel, the remaining plants take the extra load—potentially triggering a chain reaction across the entire map.
* **Maintenance & Wear:** Aging generators lose efficiency and require periodic spare-part deliveries to avoid sudden breakdowns.

---

## 6. Progression & Economy

* **Income:** Earned automatically by selling megawatt-hours ($MWh$) to the city, with bonuses for stable uptime and green energy quotas.
* **Research Tree:** Unlock larger turbines, smart grid automation, high-voltage lines, trains, and nuclear technology.
* **Contracts & Challenges:** Complete optional goals (e.g., *"Survive the summer heatwave with 0 blackouts"* or *"Power the Industrial Park with 50% renewables"*) for extra funding.

---

## 7. Solo Dev Strategy & Scope

To keep **E-Factory** achievable as a solo developer without burning out, development is divided into clear, modular milestones:

* **Visual Style:** Clean, stylized low-poly or crisp 2D isometric/top-down visuals. Prioritize readability of power lines, traffic flow, and overlays (heatmaps for traffic, power load, and pollution) over complex 3D assets.
* **MVP (Minimum Viable Product):**
  1. Grid-based map with basic road placement.
  2. 2–3 power plants (Coal, Solar, Battery).
  3. Simple city blocks that grow when powered.
  4. Basic agent-based traffic where coal trucks physically drive to the plant and trigger shutdowns if delayed.
* **Iterative Expansion:** Once the core loop feels fun, add more plant types, trains, weather events, and advanced traffic tools one modular system at a time.