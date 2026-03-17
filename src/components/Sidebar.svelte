<script>
  import { goals, activeGoals, completedGoals } from '../stores/goals.js';
  import { fly } from 'svelte/transition';
  
  let activeTab = 'active';
  let newSubtaskInputs = {};
  
  function completeGoal(id) {
    goals.complete(id);
  }
  
  function deleteGoal(id) {
    if (confirm('Delete this goal?')) {
      goals.remove(id);
    }
  }
  
  function addSubtask(goalId) {
    const input = newSubtaskInputs[goalId];
    if (input && input.trim()) {
      goals.addSubtask(goalId, input);
      newSubtaskInputs[goalId] = '';
    }
  }
  
  function handleSubtaskKeydown(event, goalId) {
    if (event.key === 'Enter') {
      addSubtask(goalId);
    }
  }
  
  function toggleSubtask(goalId, subtaskId) {
    goals.toggleSubtask(goalId, subtaskId);
  }
  
  function getRingLabel(ringName) {
    const labels = {
      inner: 'This Week',
      middle: 'This Month', 
      outer: 'Long Horizon'
    };
    return labels[ringName] || ringName;
  }
</script>

<aside class="sidebar">
  <div class="sidebar-header">
    <h1 class="logo">Saturn</h1>
  </div>
  
  <div class="tabs">
    <button 
      class:active={activeTab === 'active'} 
      on:click={() => activeTab = 'active'}
    >
      Active ({$activeGoals.length})
    </button>
    <button 
      class:active={activeTab === 'completed'} 
      on:click={() => activeTab = 'completed'}
    >
      Stars ({$completedGoals.length})
    </button>
  </div>
  
  <div class="goals-list">
    {#if activeTab === 'active'}
      {#each $activeGoals as goal (goal.id)}
        <div class="goal-card" transition:fly={{ y: 20, duration: 200 }}>
          <div class="goal-header">
            <span class="goal-ring" class:inner={goal.ring === 'inner'} class:middle={goal.ring === 'middle'} class:outer={goal.ring === 'outer'}>
              {getRingLabel(goal.ring)}
            </span>
            <div class="goal-actions">
              <button class="complete-btn" on:click={() => completeGoal(goal.id)} title="Complete">
                ✓
              </button>
              <button class="delete-btn" on:click={() => deleteGoal(goal.id)} title="Delete">
                ×
              </button>
            </div>
          </div>
          
          <h3 class="goal-title">{goal.title}</h3>
          
          <div class="subtasks">
            {#each goal.subtasks as subtask (subtask.id)}
              <div 
                class="subtask" 
                class:completed={subtask.completed}
                on:click={() => toggleSubtask(goal.id, subtask.id)}
              >
                <span class="checkbox">{subtask.completed ? '☑' : '☐'}</span>
                {subtask.title}
              </div>
            {/each}
            
            <div class="add-subtask">
              <input 
                type="text"
                placeholder="+ Add subtask..."
                bind:value={newSubtaskInputs[goal.id]}
                on:keydown={(e) => handleSubtaskKeydown(e, goal.id)}
              />
            </div>
          </div>
        </div>
      {/each}
      
      {#if $activeGoals.length === 0}
        <div class="empty-state">
          <p>No active goals</p>
          <p class="hint">Click on a ring to add one</p>
        </div>
      {/if}
      
    {:else}
      {#each $completedGoals as goal (goal.id)}
        <div class="goal-card completed" transition:fly={{ y: 20, duration: 200 }}>
          <div class="goal-header">
            <span class="goal-ring completed">★ Star</span>
            <span class="completion-date">
              {new Date(goal.completedAt).toLocaleDateString()}
            </span>
          </div>
          
          <h3 class="goal-title">{goal.title}</h3>
          
          {#if goal.subtasks && goal.subtasks.length > 0}
            <div class="subtasks">
              <div class="subtask completed">
                {goal.subtasks.filter(s => s.completed).length}/{goal.subtasks.length} subtasks complete
              </div>
            </div>
          {/if}
        </div>
      {/each}
      
      {#if $completedGoals.length === 0}
        <div class="empty-state">
          <p>No completed goals yet</p>
          <p class="hint">Complete a goal to see it here as a star</p>
        </div>
      {/if}
    {/if}
  </div>
  
  <div class="sidebar-footer">
    <p class="hint">Click on a ring to add a goal</p>
    <p class="hint">Moons orbit toward 12 o'clock = deadline</p>
  </div>
</aside>

<style>
  .sidebar {
    width: 320px;
    height: 100%;
    background: #0e0e12;
    border-left: 1px solid #222;
    display: flex;
    flex-direction: column;
  }
  
  .sidebar-header {
    padding: 20px;
    border-bottom: 1px solid #222;
  }
  
  .logo {
    font-size: 24px;
    font-weight: 300;
    color: #d4af37;
    letter-spacing: 4px;
  }
  
  .tabs {
    display: flex;
    border-bottom: 1px solid #222;
  }
  
  .tabs button {
    flex: 1;
    padding: 12px;
    background: none;
    border: none;
    color: #666;
    cursor: pointer;
    font-size: 13px;
    transition: color 0.2s;
  }
  
  .tabs button.active {
    color: #d4af37;
    border-bottom: 2px solid #d4af37;
  }
  
  .goals-list {
    flex: 1;
    overflow-y: auto;
    padding: 16px;
  }
  
  .goal-card {
    background: #1a1a20;
    border: 1px solid #2a2a32;
    border-radius: 8px;
    padding: 12px;
    margin-bottom: 12px;
  }
  
  .goal-card.completed {
    opacity: 0.7;
    border-color: #2a2a35;
  }
  
  .goal-header {
    display: flex;
    justify-content: space-between;
    align-items: center;
    margin-bottom: 8px;
  }
  
  .goal-ring {
    font-size: 10px;
    text-transform: uppercase;
    letter-spacing: 1px;
    padding: 2px 6px;
    border-radius: 3px;
    background: #252530;
    color: #888;
  }
  
  .goal-ring.inner { color: #4af; }
  .goal-ring.middle { color: #fa4; }
  .goal-ring.outer { color: #a4f; }
  .goal-ring.completed { color: #d4af37; }
  
  .completion-date {
    font-size: 11px;
    color: #666;
  }
  
  .goal-actions {
    display: flex;
    gap: 4px;
  }
  
  .goal-actions button {
    background: none;
    border: none;
    color: #555;
    cursor: pointer;
    padding: 4px 8px;
    font-size: 14px;
  }
  
  .goal-actions .complete-btn:hover {
    color: #4a9;
  }
  
  .goal-actions .delete-btn:hover {
    color: #f44;
  }
  
  .goal-title {
    font-size: 14px;
    font-weight: 500;
    color: #e0e0e0;
    margin-bottom: 8px;
  }
  
  .subtasks {
    font-size: 12px;
  }
  
  .subtask {
    display: flex;
    align-items: center;
    gap: 6px;
    padding: 4px 0;
    color: #888;
    cursor: pointer;
  }
  
  .subtask.completed {
    text-decoration: line-through;
    color: #555;
  }
  
  .checkbox {
    font-size: 14px;
  }
  
  .add-subtask {
    margin-top: 8px;
  }
  
  .add-subtask input {
    width: 100%;
    padding: 6px 8px;
    background: #151518;
    border: 1px solid #2a2a32;
    border-radius: 4px;
    color: #aaa;
    font-size: 12px;
  }
  
  .add-subtask input:focus {
    outline: none;
    border-color: #444;
  }
  
  .empty-state {
    text-align: center;
    padding: 40px 20px;
    color: #555;
  }
  
  .empty-state p {
    margin-bottom: 8px;
  }
  
  .empty-state .hint {
    font-size: 12px;
    color: #444;
  }
  
  .sidebar-footer {
    padding: 16px;
    border-top: 1px solid #222;
  }
  
  .sidebar-footer .hint {
    font-size: 11px;
    color: #444;
    margin-bottom: 4px;
  }
</style>
