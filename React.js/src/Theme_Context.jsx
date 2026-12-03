import { useContext } from "react"
import { ThemeDataContext } from "./Context/Theme"

const Theme_Context = () => {

  const [theme, setTheme] = useContext(ThemeDataContext)

  const changeTheme = () => {
      setTheme(theme === 'Light' ? 'Dark' : 'Light')
  }

  const isDarkTheme = theme === 'Dark'

  return (
    <div
      style={{
        backgroundColor: isDarkTheme ? '#333' : '#fff',
        color: isDarkTheme ? '#fff' : '#000',
        padding: '40px 20px',
        minHeight: '300px',
        transition: 'all 0.4s ease'
      }}>
      <h1>Context API</h1>

      <h2>Current Theme : {theme}</h2>
      <button onClick={changeTheme}>Change Theme</button>
    </div>
  )
}

export default Theme_Context