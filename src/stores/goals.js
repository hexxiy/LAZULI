import { writable, derived } from 'svelte/store';

const STORAGE_KEY = 'saturn-goals';

// Load from localStorage
function loadGoals() {
  if (typeof localStorage === 'undefined') return [];
  const stored = localStorage.getItem(STORAGE_KEY);
  if (stored) {
    try {
      return JSON.parse(stored);
    } catch {
      return [];
    }
  }
  return [];
}

// Save to localStorage
function saveGoals(goalsList) {
  if (typeof localStorage !== 'undefined') {
    localStorage.setItem(STORAGE_KEY, JSON.stringify(goalsList));
  }
}

function createGoalsStore() {
  const { subscribe, set, update } = writable(loadGoals());
  
  return {
    subscribe,
    
    add(goal) {
      update(goalsList => {
        const newGoal = {
          id: typeof crypto !== 'undefined' && crypto.randomUUID ? crypto.randomUUID() : 'id-' + Math.random().toString(36).slice(2) + Date.now(),
          title: goal.title,
          ring: goal.ring,
          orbitPosition: (goal.orbitPosition !== undefined && goal.orbitPosition !== null) ? goal.orbitPosition : Math.random(),
          subtasks: [],
          status: 'active',
          brightness: 0.8,
          size: 'normal',
          createdAt: new Date().toISOString(),
          completedAt: null
        };
        const updated = [...goalsList, newGoal];
        saveGoals(updated);
        return updated;
      });
    },
    
    remove(id) {
      update(goalsList => {
        const updated = goalsList.filter(g => g.id !== id);
        saveGoals(updated);
        return updated;
      });
    },
    
    complete(id) {
      update(goalsList => {
        const updated = goalsList.map(g => {
          if (g.id === id) {
            return {
              ...g,
              status: 'completed',
              completedAt: new Date().toISOString()
            };
          }
          return g;
        });
        saveGoals(updated);
        return updated;
      });
    },
    
    update(id, changes) {
      update(goalsList => {
        const updated = goalsList.map(g => 
          g.id === id ? { ...g, ...changes } : g
        );
        saveGoals(updated);
        return updated;
      });
    },
    
    addSubtask(goalId, subtaskTitle) {
      const trimmedTitle = subtaskTitle.trim();
      if (!trimmedTitle) return;
      update(goalsList => {
        const updated = goalsList.map(g => {
          if (g.id === goalId) {
            return {
              ...g,
              subtasks: [...g.subtasks, {
                id: typeof crypto !== 'undefined' && crypto.randomUUID ? crypto.randomUUID() : 'id-' + Math.random().toString(36).slice(2) + Date.now(),
                title: trimmedTitle,
                completed: false
              }]
            };
          }
          return g;
        });
        saveGoals(updated);
        return updated;
      });
    },
    
    toggleSubtask(goalId, subtaskId) {
      update(goalsList => {
        const updated = goalsList.map(g => {
          if (g.id === goalId) {
            return {
              ...g,
              subtasks: g.subtasks.map(s =>
                s.id === subtaskId ? { ...s, completed: !s.completed } : s
              )
            };
          }
          return g;
        });
        saveGoals(updated);
        return updated;
      });
    },
    
    reset() {
      set([]);
      saveGoals([]);
    }
  };
}

export const goals = createGoalsStore();

// Derived stores
export const activeGoals = derived(goals, $goals => 
  $goals.filter(g => g.status === 'active')
);

export const completedGoals = derived(goals, $goals => 
  $goals.filter(g => g.status === 'completed')
    .sort((a, b) => new Date(b.completedAt) - new Date(a.completedAt))
);
