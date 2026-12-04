# AI Memory Visualizer — Step-by-Step Memory Maps

## 1. `stack_example.c`

### Execution Checkpoints
* **Checkpoint S1 (Function Entry):**
* **Checkpoint S2 (Mid-Execution / Recursion or Call):**
* **Checkpoint S3 (Function Return / Frame Teardown):**

| Step | Active Stack Frames & Locals | Heap Blocks | Pointer Values & Aliases | Object Lifetimes |
| :--- | :--- | :--- | :--- | :--- |
| S1 | | None | | |
| S2 | | None | | |
| S3 | | None | | |

---

## 2. `aliasing_example.c`

### Execution Checkpoints
* **Checkpoint A1 (Allocation & Initial Pointer):**
* **Checkpoint A2 (Alias Creation / Reassignment):**
* **Checkpoint A3 (Release / Scope Exit):**

| Step | Active Stack Frames & Locals | Heap Blocks | Pointer Values & Aliases | Object Lifetimes |
| :--- | :--- | :--- | :--- | :--- |
| A1 | | | | |
| A2 | | | | |
| A3 | | | | |

---

## 3. `heap_example.c` (Optional)

### Execution Checkpoints
* **Checkpoint H1 (Allocation):**
* **Checkpoint H2 (Mutation / Reassignment):**
* **Checkpoint H3 (Free / Leak State):**

| Step | Active Stack Frames & Locals | Heap Blocks | Pointer Values & Aliases | Object Lifetimes |
| :--- | :--- | :--- | :--- | :--- |
| H1 | | | | |
| H2 | | | | |
| H3 | | | | |

---

## 4. Critical AI Audit & Corrections

### Audit 1: [Program Name & Checkpoint]
* **AI Output / Claim:**
* **Why It Was Wrong / Incomplete:**
* **Corrected Memory State & Reasoning:**
