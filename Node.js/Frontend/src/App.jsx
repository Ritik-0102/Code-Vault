import axios from 'axios'
import { useState , useEffect } from 'react'

const App = () => {

  const [Jokes, setJokes] = useState([])

  useEffect(() => {
    axios.get('/api/data')
      .then(response => {
        setJokes(response.data);
      })
      .catch(error => {
        console.error('Error fetching jokes:', error);
      });
  });

  return (
    <div>
      <h1>This is My APP</h1>

      <h2>Jokes =&gt; </h2>
      {Jokes.map((joke) => 
          <h4 key={joke.id}> - {joke.joke}</h4>
      )}

    </div>
  )
}

export default App
